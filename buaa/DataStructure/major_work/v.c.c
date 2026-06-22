#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRIE_ALPHA 38

typedef struct {
    int child[TRIE_ALPHA];
    int val;
} TrieNode;

typedef struct {
    TrieNode *node;
    int size;
    int cap;
} Trie;

typedef struct {
    const char *text;
    int len;
    double sem;
    double st[7];
} Sentence;

typedef struct {
    int idx;
    double score;
} Rank;

static unsigned char lower_tab[256];
static unsigned char space_tab[256];
static unsigned char punct_tab[256];
static unsigned char sep_tab[256];
static unsigned char upper_tab[256];
static unsigned char digit_tab[256];
static unsigned char vowel_tab[256];
static unsigned char trie_tab[256];

static Trie stop_trie;
static Trie query_trie;
static Trie sent_trie;

static int *query_freq = NULL;
static int *query_seen = NULL;
static int query_count = 0;
static int query_cap = 0;
static double query_norm_sq = 0.0;

static Sentence *docs = NULL;
static int doc_count = 0;
static int doc_cap = 0;
static char *document_buf = NULL;

static void *xmalloc(size_t size)
{
    void *p = malloc(size ? size : 1);
    if (p == NULL)
        exit(1);
    return p;
}

static void *xcalloc(size_t n, size_t size)
{
    void *p = calloc(n ? n : 1, size ? size : 1);
    if (p == NULL)
        exit(1);
    return p;
}

static void *xrealloc(void *ptr, size_t size)
{
    void *p = realloc(ptr, size ? size : 1);
    if (p == NULL)
        exit(1);
    return p;
}

static double fast_sqrt(double x)
{
    union {
        double d;
        unsigned long long u;
    } v;

    if (x <= 0.0)
        return 0.0;

    v.d = x;
    v.u = (v.u >> 1) + 0x1ff8000000000000ULL;
    for (int i = 0; i < 7; i++)
        v.d = 0.5 * (v.d + x / v.d);
    return v.d;
}

static void init_char_tables(void)
{
    for (int i = 0; i < 256; i++) {
        lower_tab[i] = (unsigned char)i;
        trie_tab[i] = 37;
    }

    space_tab[(unsigned char)' '] = 1;
    space_tab[(unsigned char)'\f'] = 1;
    space_tab[(unsigned char)'\n'] = 1;
    space_tab[(unsigned char)'\r'] = 1;
    space_tab[(unsigned char)'\t'] = 1;
    space_tab[(unsigned char)'\v'] = 1;

    for (int c = '!'; c <= '/'; c++)
        punct_tab[c] = 1;
    for (int c = ':'; c <= '@'; c++)
        punct_tab[c] = 1;
    for (int c = '['; c <= '`'; c++)
        punct_tab[c] = 1;
    for (int c = '{'; c <= '~'; c++)
        punct_tab[c] = 1;

    for (int c = 'A'; c <= 'Z'; c++) {
        lower_tab[c] = (unsigned char)(c - 'A' + 'a');
        upper_tab[c] = 1;
        trie_tab[c] = (unsigned char)(c - 'A');
    }
    for (int c = 'a'; c <= 'z'; c++)
        trie_tab[c] = (unsigned char)(c - 'a');
    for (int c = '0'; c <= '9'; c++) {
        digit_tab[c] = 1;
        trie_tab[c] = (unsigned char)(26 + c - '0');
    }
    trie_tab[(unsigned char)'\''] = 36;

    for (int i = 0; i < 256; i++)
        sep_tab[i] = (unsigned char)(space_tab[i] ||
                                     (punct_tab[i] && i != '\''));

    vowel_tab[(unsigned char)'a'] = 1;
    vowel_tab[(unsigned char)'e'] = 1;
    vowel_tab[(unsigned char)'i'] = 1;
    vowel_tab[(unsigned char)'o'] = 1;
    vowel_tab[(unsigned char)'u'] = 1;
}

static void trie_init(Trie *t, int cap)
{
    if (cap < 2)
        cap = 2;
    t->cap = cap;
    t->size = 1;
    t->node = (TrieNode *)xcalloc((size_t)t->cap, sizeof(TrieNode));
}

static int trie_new_node(Trie *t)
{
    int id;

    if (t->size == t->cap) {
        int old = t->cap;
        t->cap *= 2;
        t->node = (TrieNode *)xrealloc(t->node,
                                       sizeof(TrieNode) * (size_t)t->cap);
        memset(t->node + old, 0, sizeof(TrieNode) * (size_t)(t->cap - old));
    }

    id = t->size++;
    return id;
}

static int trie_step_add(Trie *t, int state, int key)
{
    int next = t->node[state].child[key];

    if (next == 0) {
        next = trie_new_node(t);
        t->node[state].child[key] = next;
    }
    return next;
}

static FILE *open_data_file(const char *name)
{
    FILE *fp = fopen(name, "rb");
    char path[256];

    if (fp != NULL)
        return fp;

    if (snprintf(path, sizeof(path), "question/%s", name) >= (int)sizeof(path))
        return NULL;
    return fopen(path, "rb");
}

static void load_stop_words(void)
{
    FILE *fp = open_data_file("stopList.txt");
    int ch;
    int state = 0;
    int in_word = 0;

    if (fp == NULL)
        return;

    while ((ch = fgetc(fp)) != EOF) {
        unsigned char c = (unsigned char)ch;

        if (space_tab[c]) {
            if (in_word) {
                stop_trie.node[state].val = 1;
                state = 0;
                in_word = 0;
            }
        } else {
            int key = trie_tab[lower_tab[c]];
            state = trie_step_add(&stop_trie, state, key);
            in_word = 1;
        }
    }

    if (in_word)
        stop_trie.node[state].val = 1;

    fclose(fp);
}

static int is_stop_state(int ok, int state)
{
    return ok && state != 0 && stop_trie.node[state].val != 0;
}

static int query_get_or_add(const char *word, int len)
{
    int state = 0;

    for (int i = 0; i < len; i++) {
        int key = trie_tab[lower_tab[(unsigned char)word[i]]];
        state = trie_step_add(&query_trie, state, key);
    }

    if (query_trie.node[state].val == 0) {
        if (query_count == query_cap) {
            query_cap = query_cap == 0 ? 16 : query_cap * 2;
            query_freq = (int *)xrealloc(query_freq,
                                         sizeof(int) * (size_t)query_cap);
            query_seen = (int *)xrealloc(query_seen,
                                         sizeof(int) * (size_t)query_cap);
        }
        query_trie.node[state].val = ++query_count;
        query_freq[query_count - 1] = 0;
        query_seen[query_count - 1] = 0;
    }

    return query_trie.node[state].val - 1;
}

static int query_find_state(int ok, int state)
{
    if (ok && state != 0 && query_trie.node[state].val != 0)
        return query_trie.node[state].val - 1;
    return -1;
}

static void finish_query_word(const char *text, int begin, int len,
                              int stop_ok, int stop_state)
{
    int qid;

    if (is_stop_state(stop_ok, stop_state))
        return;

    qid = query_get_or_add(text + begin, len);
    query_freq[qid]++;
}

static void process_query_text(const char *text, int len)
{
    int in_word = 0;
    int begin = 0;
    int word_len = 0;
    int stop_state = 0;
    int stop_ok = 1;

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)text[i];

        if (sep_tab[c]) {
            if (in_word) {
                finish_query_word(text, begin, word_len, stop_ok, stop_state);
                in_word = 0;
            }
        } else {
            int key = trie_tab[lower_tab[c]];

            if (!in_word) {
                in_word = 1;
                begin = i;
                word_len = 0;
                stop_state = 0;
                stop_ok = 1;
            }

            word_len++;
            if (stop_ok) {
                int next = stop_trie.node[stop_state].child[key];
                if (next != 0)
                    stop_state = next;
                else
                    stop_ok = 0;
            }
        }
    }

    if (in_word)
        finish_query_word(text, begin, word_len, stop_ok, stop_state);
}

static void sent_trie_reset(void)
{
    if (sent_trie.node == NULL) {
        trie_init(&sent_trie, 1024);
        return;
    }

    memset(sent_trie.node, 0, sizeof(TrieNode) * (size_t)sent_trie.size);
    sent_trie.size = 1;
}

static int sent_count_word(const char *word, int len)
{
    int state = 0;

    for (int i = 0; i < len; i++) {
        int key = trie_tab[lower_tab[(unsigned char)word[i]]];
        state = trie_step_add(&sent_trie, state, key);
    }

    return ++sent_trie.node[state].val;
}

static void finish_norm_word(const char *text, int begin, int len,
                             int stop_ok, int stop_state,
                             double *norm_sq)
{
    int count;

    if (is_stop_state(stop_ok, stop_state))
        return;

    count = sent_count_word(text + begin, len);
    *norm_sq += (double)(2 * count - 1);
}

static double compute_doc_norm_sq(const char *text, int len)
{
    int in_word = 0;
    int begin = 0;
    int word_len = 0;
    int stop_state = 0;
    int stop_ok = 1;
    double norm_sq = 0.0;

    sent_trie_reset();

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)text[i];

        if (sep_tab[c]) {
            if (in_word) {
                finish_norm_word(text, begin, word_len, stop_ok, stop_state,
                                 &norm_sq);
                in_word = 0;
            }
        } else {
            int key = trie_tab[lower_tab[c]];

            if (!in_word) {
                in_word = 1;
                begin = i;
                word_len = 0;
                stop_state = 0;
                stop_ok = 1;
            }

            word_len++;
            if (stop_ok) {
                int next = stop_trie.node[stop_state].child[key];
                if (next != 0)
                    stop_state = next;
                else
                    stop_ok = 0;
            }
        }
    }

    if (in_word)
        finish_norm_word(text, begin, word_len, stop_ok, stop_state, &norm_sq);

    return norm_sq;
}

static void normalize_struct(double st[7])
{
    double min_v = st[0];
    double max_v = st[0];
    double norm_sq = 0.0;

    for (int i = 1; i < 7; i++) {
        if (st[i] < min_v)
            min_v = st[i];
        if (st[i] > max_v)
            max_v = st[i];
    }

    if (max_v <= min_v) {
        for (int i = 0; i < 7; i++)
            st[i] = 0.0;
        return;
    }

    {
        double inv_range = 1.0 / (max_v - min_v);
        for (int i = 0; i < 7; i++) {
            st[i] = (st[i] - min_v) * inv_range;
            norm_sq += st[i] * st[i];
        }
    }

    if (norm_sq > 0.0) {
        double inv_norm = 1.0 / fast_sqrt(norm_sq);
        for (int i = 0; i < 7; i++)
            st[i] *= inv_norm;
    }
}

static void finish_doc_word(int len, int vowels,
                            int stop_ok, int stop_state,
                            int query_ok, int query_state,
                            int need_sem, int need_struct,
                            int *word_count, double *sum_len,
                            double *sum_len_sq, double *sum_vowel_ratio,
                            double *raw_dot)
{
    int qid;

    if (need_struct && is_stop_state(stop_ok, stop_state))
        return;

    if (need_struct) {
        (*word_count)++;
        *sum_len += len;
        *sum_len_sq += (double)len * len;
        *sum_vowel_ratio += (double)vowels / len;
    }

    if (!need_sem)
        return;

    qid = query_find_state(query_ok, query_state);
    if (qid >= 0) {
        *raw_dot += query_freq[qid];
        if (!query_seen[qid]) {
            query_seen[qid] = 1;
            query_norm_sq += (double)query_freq[qid] * query_freq[qid];
        }
    }
}

static double process_text(const char *text, int len,
                           int need_sem, int need_struct, double st[7])
{
    int valid_chars = 0;
    int punct_count = 0;
    int upper_count = 0;
    int digit_count = 0;
    int word_count = 0;
    int in_word = 0;
    int word_len = 0;
    int vowels = 0;
    int stop_state = 0;
    int stop_ok = 1;
    int query_state = 0;
    int query_ok = 1;
    double sum_len = 0.0;
    double sum_len_sq = 0.0;
    double sum_vowel_ratio = 0.0;
    double raw_dot = 0.0;

    if (need_struct) {
        for (int i = 0; i < len; i++) {
            unsigned char c = (unsigned char)text[i];
            valid_chars += !space_tab[c];
            punct_count += punct_tab[c];
            upper_count += upper_tab[c];
            digit_count += digit_tab[c];
        }
    }

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)text[i];

        if (sep_tab[c]) {
            if (in_word) {
                finish_doc_word(word_len, vowels, stop_ok, stop_state,
                                query_ok, query_state, need_sem, need_struct,
                                &word_count, &sum_len, &sum_len_sq,
                                &sum_vowel_ratio, &raw_dot);
                in_word = 0;
            }
        } else {
            unsigned char lc = lower_tab[c];
            int key = trie_tab[lc];

            if (!in_word) {
                in_word = 1;
                word_len = 0;
                vowels = 0;
                stop_state = 0;
                stop_ok = 1;
                query_state = 0;
                query_ok = 1;
            }

            word_len++;
            if (need_struct)
                vowels += vowel_tab[lc];

            if (need_struct && stop_ok) {
                int next = stop_trie.node[stop_state].child[key];
                if (next != 0)
                    stop_state = next;
                else
                    stop_ok = 0;
            }

            if (need_sem && query_ok) {
                int next = query_trie.node[query_state].child[key];
                if (next != 0)
                    query_state = next;
                else
                    query_ok = 0;
            }
        }
    }

    if (in_word)
        finish_doc_word(word_len, vowels, stop_ok, stop_state,
                        query_ok, query_state, need_sem, need_struct,
                        &word_count, &sum_len, &sum_len_sq,
                        &sum_vowel_ratio, &raw_dot);

    if (need_struct) {
        if (word_count == 0) {
            for (int i = 0; i < 7; i++)
                st[i] = 0.0;
        } else {
            double avg_len = sum_len / word_count;
            st[0] = avg_len;
            st[1] = sum_len_sq / word_count - avg_len * avg_len;
            st[2] = (double)word_count;
            st[3] = sum_vowel_ratio / word_count;
            st[4] = valid_chars > 0 ? (double)punct_count / valid_chars : 0.0;
            st[5] = valid_chars > 0 ? (double)upper_count / valid_chars : 0.0;
            st[6] = valid_chars > 0 ? (double)digit_count / valid_chars : 0.0;
            normalize_struct(st);
        }
    }

    if (need_sem && raw_dot > 0.0) {
        double doc_norm_sq = compute_doc_norm_sq(text, len);
        if (doc_norm_sq > 0.0)
            return raw_dot / fast_sqrt(doc_norm_sq);
    }
    return 0.0;
}

static char *read_whole_file(const char *name, long *out_size)
{
    FILE *fp = open_data_file(name);
    char *buf;
    long size;

    *out_size = 0;
    if (fp == NULL)
        return NULL;

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }

    size = ftell(fp);
    if (size < 0) {
        fclose(fp);
        return NULL;
    }
    rewind(fp);

    buf = (char *)xmalloc((size_t)size + 1);
    if (size > 0) {
        size_t got = fread(buf, 1, (size_t)size, fp);
        if (got < (size_t)size)
            size = (long)got;
    }
    buf[size] = '\0';
    fclose(fp);

    *out_size = size;
    return buf;
}

static void ensure_doc_capacity(void)
{
    if (doc_count < doc_cap)
        return;

    doc_cap = doc_cap == 0 ? 1024 : doc_cap * 2;
    docs = (Sentence *)xrealloc(docs, sizeof(Sentence) * (size_t)doc_cap);
}

static void add_sentence(const char *start, int len,
                         int need_sem, int need_struct)
{
    Sentence *s;

    ensure_doc_capacity();
    s = &docs[doc_count];
    s->text = start;
    s->len = len;
    s->sem = 0.0;
    for (int i = 0; i < 7; i++)
        s->st[i] = 0.0;

    if (need_sem || need_struct)
        s->sem = process_text(start, len, need_sem, need_struct, s->st);

    doc_count++;
}

static void load_document(int need_sem, int need_struct)
{
    long size = 0;
    long start = -1;

    document_buf = read_whole_file("document.txt", &size);
    if (document_buf == NULL)
        return;

    for (long i = 0; i < size; i++) {
        unsigned char c = (unsigned char)document_buf[i];

        if (start < 0) {
            if (space_tab[c])
                continue;
            start = i;
        }

        if (c == '.' || c == '?' || c == '!' || c == '\n') {
            add_sentence(document_buf + start, (int)(i - start + 1),
                         need_sem, need_struct);
            start = -1;
        }
    }

    if (start >= 0)
        add_sentence(document_buf + start, (int)(size - start),
                     need_sem, need_struct);
}

static char *read_query_line(int *out_len)
{
    char *buf = NULL;
    int len = 0;
    int cap = 0;
    int ch;

    while ((ch = getchar()) != EOF && ch != '\n') {
        if (len + 1 >= cap) {
            cap = cap == 0 ? 128 : cap * 2;
            buf = (char *)xrealloc(buf, (size_t)cap);
        }
        buf[len++] = (char)ch;
    }

    if (len > 0 && buf[len - 1] == '\r')
        len--;

    if (len + 1 >= cap) {
        cap = cap == 0 ? 1 : cap + 1;
        buf = (char *)xrealloc(buf, (size_t)cap);
    }
    buf[len] = '\0';
    *out_len = len;
    return buf;
}

static double read_double_fast(void)
{
    int ch;
    int neg = 0;
    double val = 0.0;
    double base = 0.1;

    do {
        ch = getchar();
    } while (ch != EOF && space_tab[(unsigned char)ch]);

    if (ch == '-') {
        neg = 1;
        ch = getchar();
    } else if (ch == '+') {
        ch = getchar();
    }

    while (ch >= '0' && ch <= '9') {
        val = val * 10.0 + (ch - '0');
        ch = getchar();
    }

    if (ch == '.') {
        ch = getchar();
        while (ch >= '0' && ch <= '9') {
            val += (ch - '0') * base;
            base *= 0.1;
            ch = getchar();
        }
    }

    return neg ? -val : val;
}

static int read_int_fast(void)
{
    int ch;
    int neg = 0;
    int val = 0;

    do {
        ch = getchar();
    } while (ch != EOF && space_tab[(unsigned char)ch]);

    if (ch == '-') {
        neg = 1;
        ch = getchar();
    } else if (ch == '+') {
        ch = getchar();
    }

    while (ch >= '0' && ch <= '9') {
        val = val * 10 + (ch - '0');
        ch = getchar();
    }

    return neg ? -val : val;
}

static double struct_dot(const double a[7], const double b[7])
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] +
           a[3] * b[3] + a[4] * b[4] + a[5] * b[5] +
           a[6] * b[6];
}

static int cmp_rank(const void *a, const void *b)
{
    const Rank *ra = (const Rank *)a;
    const Rank *rb = (const Rank *)b;

    if (ra->score < rb->score)
        return 1;
    if (ra->score > rb->score)
        return -1;
    return ra->idx - rb->idx;
}

static int rank_better(const Rank *a, const Rank *b)
{
    if (a->score > b->score)
        return 1;
    if (a->score < b->score)
        return 0;
    return a->idx < b->idx;
}

static int rank_worse(const Rank *a, const Rank *b)
{
    return rank_better(b, a);
}

static void swap_rank(Rank *a, Rank *b)
{
    Rank t = *a;
    *a = *b;
    *b = t;
}

static void heap_sift_up(Rank heap[], int pos)
{
    while (pos > 0) {
        int parent = (pos - 1) >> 1;
        if (!rank_worse(&heap[pos], &heap[parent]))
            break;
        swap_rank(&heap[pos], &heap[parent]);
        pos = parent;
    }
}

static void heap_sift_down(Rank heap[], int size, int pos)
{
    for (;;) {
        int left = pos * 2 + 1;
        int right = left + 1;
        int worst = pos;

        if (left < size && rank_worse(&heap[left], &heap[worst]))
            worst = left;
        if (right < size && rank_worse(&heap[right], &heap[worst]))
            worst = right;
        if (worst == pos)
            break;

        swap_rank(&heap[pos], &heap[worst]);
        pos = worst;
    }
}

static void print_sentence(const Sentence *s)
{
    int len = s->len;

    while (len > 0 && (s->text[len - 1] == '\n' || s->text[len - 1] == '\r'))
        len--;

    fwrite(s->text, 1, (size_t)len, stdout);
    putchar('\n');
}

int main(void)
{
    char *query;
    int query_len;
    double alpha;
    double beta;
    int k;
    int need_sem;
    int need_struct;
    int out_count;
    int use_heap;
    double query_st[7] = {0.0};
    Rank *rank;

    init_char_tables();

    query = read_query_line(&query_len);
    alpha = read_double_fast();
    k = read_int_fast();
    if (alpha < 0.0)
        alpha = 0.0;
    else if (alpha > 1.0)
        alpha = 1.0;

    beta = 1.0 - alpha;
    need_sem = alpha != 0.0;
    need_struct = beta != 0.0;

    trie_init(&stop_trie, 2048);
    load_stop_words();

    if (need_sem) {
        trie_init(&query_trie, 128);
        process_query_text(query, query_len);
        if (query_count == 0)
            need_sem = 0;
    }

    load_document(need_sem, need_struct);

    if (need_struct)
        process_text(query, query_len, 0, 1, query_st);

    if (need_sem && query_norm_sq > 0.0) {
        double inv_query_norm = 1.0 / fast_sqrt(query_norm_sq);
        for (int i = 0; i < doc_count; i++)
            docs[i].sem *= inv_query_norm;
    }

    out_count = k < doc_count ? k : doc_count;
    if (out_count < 0)
        out_count = 0;
    if (out_count == 0)
        return 0;

    use_heap = out_count < doc_count / 2;
    rank = (Rank *)xmalloc(sizeof(Rank) *
                           (size_t)(use_heap ? out_count : doc_count));

    if (use_heap) {
        int heap_size = 0;

        for (int i = 0; i < doc_count; i++) {
            Rank cur;
            cur.idx = i;
            cur.score = (need_sem ? alpha * docs[i].sem : 0.0) +
                        (need_struct ? beta * struct_dot(query_st, docs[i].st)
                                     : 0.0);

            if (heap_size < out_count) {
                rank[heap_size] = cur;
                heap_sift_up(rank, heap_size);
                heap_size++;
            } else if (rank_better(&cur, &rank[0])) {
                rank[0] = cur;
                heap_sift_down(rank, heap_size, 0);
            }
        }

        qsort(rank, (size_t)out_count, sizeof(Rank), cmp_rank);
    } else {
        for (int i = 0; i < doc_count; i++) {
            rank[i].idx = i;
            rank[i].score = (need_sem ? alpha * docs[i].sem : 0.0) +
                            (need_struct ? beta * struct_dot(query_st, docs[i].st)
                                         : 0.0);
        }

        qsort(rank, (size_t)doc_count, sizeof(Rank), cmp_rank);
    }

    for (int i = 0; i < out_count; i++)
        print_sentence(&docs[rank[i].idx]);

    return 0;
}

