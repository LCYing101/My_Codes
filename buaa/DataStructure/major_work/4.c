#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRIE_ALPHA 38
#define WORD_STACK 256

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
    int id;
    int count;
    double value;
} Term;

typedef struct {
    int doc;
    double value;
} Posting;

typedef struct {
    Posting *item;
    int size;
    int cap;
} PostingList;

typedef struct {
    const char *text;
    int len;
    double st[7];
    double st_inv_norm;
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

static Trie stop_trie;
static Trie dict_trie;
static int dict_count = 0;

static PostingList *postings = NULL;
static int postings_cap = 0;

static Sentence *docs = NULL;
static int doc_count = 0, doc_cap = 0;
static char *document_buf = NULL;

static int *mark = NULL;
static int *freq = NULL;
static int mark_cap = 0;
static int stamp = 1;
static int *cur_ids = NULL;
static int cur_count = 0, cur_cap = 0;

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
    for (int i = 0; i < 6; i++)
        v.d = 0.5 * (v.d + x / v.d);
    return v.d;
}

static void init_char_tables(void)
{
    for (int i = 0; i < 256; i++) {
        unsigned char c = (unsigned char)i;
        lower_tab[i] = (unsigned char)tolower(c);
        space_tab[i] = (unsigned char)(isspace(c) != 0);
        punct_tab[i] = (unsigned char)(ispunct(c) != 0);
        sep_tab[i] = (unsigned char)(isspace(c) || (ispunct(c) && c != '\''));
        upper_tab[i] = (unsigned char)(isupper(c) != 0);
        digit_tab[i] = (unsigned char)(isdigit(c) != 0);
    }
    vowel_tab[(unsigned char)'a'] = 1;
    vowel_tab[(unsigned char)'e'] = 1;
    vowel_tab[(unsigned char)'i'] = 1;
    vowel_tab[(unsigned char)'o'] = 1;
    vowel_tab[(unsigned char)'u'] = 1;
}

static int trie_index(unsigned char c)
{
    if (c >= 'a' && c <= 'z')
        return c - 'a';
    if (c >= '0' && c <= '9')
        return 26 + c - '0';
    if (c == '\'')
        return 36;
    return 37;
}

static void trie_init(Trie *t)
{
    t->cap = 1024;
    t->size = 1;
    t->node = (TrieNode *)xcalloc(t->cap, sizeof(TrieNode));
}

static int trie_new_node(Trie *t)
{
    int id;

    if (t->size == t->cap) {
        int old = t->cap;
        t->cap *= 2;
        t->node = (TrieNode *)xrealloc(t->node, sizeof(TrieNode) * t->cap);
        memset(t->node + old, 0, sizeof(TrieNode) * (t->cap - old));
    }

    id = t->size++;
    return id;
}

static int trie_insert_value(Trie *t, const char *word, int val)
{
    int p = 0;

    for (int i = 0; word[i] != '\0'; i++) {
        int k = trie_index((unsigned char)word[i]);
        int next = t->node[p].child[k];
        if (next == 0) {
            next = trie_new_node(t);
            t->node[p].child[k] = next;
        }
        p = next;
    }

    if (t->node[p].val == 0)
        t->node[p].val = val;
    return t->node[p].val;
}

static int trie_find_range(const Trie *t, const char *word, int len)
{
    int p = 0;

    for (int i = 0; i < len; i++) {
        int k = trie_index(lower_tab[(unsigned char)word[i]]);
        p = t->node[p].child[k];
        if (p == 0)
            return 0;
    }
    return t->node[p].val;
}

static int trie_insert_range(Trie *t, const char *word, int len, int val)
{
    int p = 0;

    for (int i = 0; i < len; i++) {
        int k = trie_index(lower_tab[(unsigned char)word[i]]);
        int next = t->node[p].child[k];
        if (next == 0) {
            next = trie_new_node(t);
            t->node[p].child[k] = next;
        }
        p = next;
    }

    if (t->node[p].val == 0)
        t->node[p].val = val;
    return t->node[p].val;
}

static void ensure_postings(int n)
{
    if (n <= postings_cap)
        return;

    {
        int old = postings_cap;
        postings_cap = postings_cap == 0 ? 1024 : postings_cap * 2;
        while (postings_cap < n)
            postings_cap *= 2;
        postings = (PostingList *)xrealloc(postings, sizeof(PostingList) * postings_cap);
        memset(postings + old, 0, sizeof(PostingList) * (postings_cap - old));
    }
}

static int dict_find_range(const char *word, int len)
{
    int val = trie_find_range(&dict_trie, word, len);
    return val == 0 ? -1 : val - 1;
}

static int dict_get_or_add_range(const char *word, int len)
{
    int val = trie_find_range(&dict_trie, word, len);

    if (val != 0)
        return val - 1;

    val = ++dict_count;
    trie_insert_range(&dict_trie, word, len, val);
    ensure_postings(dict_count);
    return val - 1;
}

static int is_stop_word_range(const char *word, int len)
{
    return trie_find_range(&stop_trie, word, len) != 0;
}

static void load_stop_words(void)
{
    FILE *fp = fopen("stopList.txt", "r");
    char word[WORD_STACK];

    if (fp == NULL)
        return;

    while (fscanf(fp, "%255s", word) == 1) {
        for (int i = 0; word[i] != '\0'; i++)
            word[i] = (char)lower_tab[(unsigned char)word[i]];
        trie_insert_value(&stop_trie, word, 1);
    }

    fclose(fp);
}

static void ensure_mark_capacity(int n)
{
    if (n <= mark_cap)
        return;

    {
        int old = mark_cap;
        mark_cap = mark_cap == 0 ? 1024 : mark_cap * 2;
        while (mark_cap < n)
            mark_cap *= 2;
        mark = (int *)xrealloc(mark, sizeof(int) * mark_cap);
        freq = (int *)xrealloc(freq, sizeof(int) * mark_cap);
        memset(mark + old, 0, sizeof(int) * (mark_cap - old));
        memset(freq + old, 0, sizeof(int) * (mark_cap - old));
    }
}

static void begin_counter(void)
{
    cur_count = 0;
    stamp++;
    if (stamp == 0) {
        memset(mark, 0, sizeof(int) * mark_cap);
        stamp = 1;
    }
}

static void counter_add_id(int id)
{
    ensure_mark_capacity(id + 1);

    if (mark[id] != stamp) {
        mark[id] = stamp;
        freq[id] = 1;
        if (cur_count == cur_cap) {
            cur_cap = cur_cap == 0 ? 64 : cur_cap * 2;
            cur_ids = (int *)xrealloc(cur_ids, sizeof(int) * cur_cap);
        }
        cur_ids[cur_count++] = id;
    } else {
        freq[id]++;
    }
}

static void make_terms(Term **terms, int *term_count)
{
    double sum = 0.0;
    Term *arr;

    if (cur_count == 0) {
        *terms = NULL;
        *term_count = 0;
        return;
    }

    for (int i = 0; i < cur_count; i++)
        sum += (double)freq[cur_ids[i]] * freq[cur_ids[i]];

    {
        double inv_norm = 1.0 / fast_sqrt(sum);
        arr = (Term *)xmalloc(sizeof(Term) * cur_count);
        for (int i = 0; i < cur_count; i++) {
            int id = cur_ids[i];
            arr[i].id = id;
            arr[i].count = freq[id];
            arr[i].value = freq[id] * inv_norm;
        }
    }

    *terms = arr;
    *term_count = cur_count;
}

static void normalize_struct(double st[7], double *inv_norm)
{
    double min_v = st[0], max_v = st[0];
    double sum = 0.0;

    for (int i = 1; i < 7; i++) {
        if (st[i] < min_v)
            min_v = st[i];
        if (st[i] > max_v)
            max_v = st[i];
    }

    if (max_v > min_v) {
        double inv_range = 1.0 / (max_v - min_v);
        for (int i = 0; i < 7; i++)
            st[i] = (st[i] - min_v) * inv_range;
    } else {
        for (int i = 0; i < 7; i++)
            st[i] = 0.0;
    }

    for (int i = 0; i < 7; i++)
        sum += st[i] * st[i];
    *inv_norm = sum > 0.0 ? 1.0 / fast_sqrt(sum) : 0.0;
}

static void process_range(const char *text, int len, int add_new_words,
                          Term **terms, int *term_count,
                          double st[7], double *st_inv_norm)
{
    int valid_chars = 0, punct_count = 0, upper_count = 0, digit_count = 0;
    int word_count = 0;
    double sum_len = 0.0, sum_len_sq = 0.0, sum_vowel_ratio = 0.0;

    begin_counter();

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)text[i];
        valid_chars += !space_tab[c];
        punct_count += punct_tab[c];
        upper_count += upper_tab[c];
        digit_count += digit_tab[c];
    }

    for (int i = 0; i < len;) {
        int begin;
        int word_len = 0;
        int vowels = 0;

        while (i < len && sep_tab[(unsigned char)text[i]])
            i++;
        if (i >= len)
            break;

        begin = i;
        while (i < len && !sep_tab[(unsigned char)text[i]]) {
            unsigned char c = lower_tab[(unsigned char)text[i]];
            vowels += vowel_tab[c];
            word_len++;
            i++;
        }

        if (word_len > 0 && !is_stop_word_range(text + begin, word_len)) {
            int id;

            word_count++;
            sum_len += word_len;
            sum_len_sq += (double)word_len * word_len;
            sum_vowel_ratio += (double)vowels / word_len;

            id = add_new_words ? dict_get_or_add_range(text + begin, word_len)
                               : dict_find_range(text + begin, word_len);
            if (id >= 0)
                counter_add_id(id);
        }
    }

    if (word_count == 0) {
        for (int i = 0; i < 7; i++)
            st[i] = 0.0;
        *st_inv_norm = 0.0;
    } else {
        double avg_len = sum_len / word_count;
        st[0] = avg_len;
        st[1] = sum_len_sq / word_count - avg_len * avg_len;
        st[2] = (double)word_count;
        st[3] = sum_vowel_ratio / word_count;
        st[4] = valid_chars > 0 ? (double)punct_count / valid_chars : 0.0;
        st[5] = valid_chars > 0 ? (double)upper_count / valid_chars : 0.0;
        st[6] = valid_chars > 0 ? (double)digit_count / valid_chars : 0.0;
        normalize_struct(st, st_inv_norm);
    }

    make_terms(terms, term_count);
}

static void add_posting(int word_id, int doc_id, double value)
{
    PostingList *pl = &postings[word_id];

    if (pl->size == pl->cap) {
        pl->cap = pl->cap == 0 ? 4 : pl->cap * 2;
        pl->item = (Posting *)xrealloc(pl->item, sizeof(Posting) * pl->cap);
    }

    pl->item[pl->size].doc = doc_id;
    pl->item[pl->size].value = value;
    pl->size++;
}

static void add_document_sentence(const char *start, int len)
{
    Sentence *s;
    Term *terms = NULL;
    int term_count = 0;

    if (doc_count == doc_cap) {
        doc_cap = doc_cap == 0 ? 1024 : doc_cap * 2;
        docs = (Sentence *)xrealloc(docs, sizeof(Sentence) * doc_cap);
    }

    s = &docs[doc_count];
    s->text = start;
    s->len = len;
    s->st_inv_norm = 0.0;

    process_range(start, len, 1, &terms, &term_count, s->st, &s->st_inv_norm);

    for (int i = 0; i < term_count; i++)
        add_posting(terms[i].id, doc_count, terms[i].value);

    free(terms);
    doc_count++;
}

static char *read_whole_file(const char *name, long *out_size)
{
    FILE *fp = fopen(name, "rb");
    char *buf;
    long size;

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

static void load_document(void)
{
    long size = 0;
    int start = -1;

    document_buf = read_whole_file("document.txt", &size);
    if (document_buf == NULL)
        return;

    for (int i = 0; i < size; i++) {
        unsigned char c = (unsigned char)document_buf[i];

        if (start < 0) {
            if (space_tab[c])
                continue;
            start = i;
        }

        if (c == '.' || c == '?' || c == '!' || c == '\n') {
            add_document_sentence(document_buf + start, i - start + 1);
            start = -1;
        }
    }

    if (start >= 0)
        add_document_sentence(document_buf + start, (int)size - start);
}

static char *read_query_line(int *out_len)
{
    char *buf = NULL;
    int len = 0, cap = 0;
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

static double struct_score(const double q[7], double q_inv, const Sentence *s)
{
    if (q_inv == 0.0 || s->st_inv_norm == 0.0)
        return 0.0;

    return (q[0] * s->st[0] + q[1] * s->st[1] + q[2] * s->st[2] +
            q[3] * s->st[3] + q[4] * s->st[4] + q[5] * s->st[5] +
            q[6] * s->st[6]) * q_inv * s->st_inv_norm;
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
        int parent = (pos - 1) / 2;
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
    Term *query_terms = NULL;
    int query_term_count = 0;
    double query_st[7], query_inv_norm;
    double alpha, beta;
    int k;
    double *sem_score;
    Rank *rank;
    int out_count;

    init_char_tables();
    trie_init(&stop_trie);
    trie_init(&dict_trie);

    load_stop_words();
    load_document();

    query = read_query_line(&query_len);
    scanf("%lf %d", &alpha,&k);

    process_range(query, query_len, 0, &query_terms, &query_term_count,
                  query_st, &query_inv_norm);

    sem_score = NULL;
    if (alpha != 0.0) {
        sem_score = (double *)xcalloc(doc_count > 0 ? doc_count : 1, sizeof(double));
        for (int i = 0; i < query_term_count; i++) {
            PostingList *pl = &postings[query_terms[i].id];
            double qv = query_terms[i].value;
            for (int j = 0; j < pl->size; j++)
                sem_score[pl->item[j].doc] += qv * pl->item[j].value;
        }
    }

    beta = 1.0 - alpha;
    out_count = k < doc_count ? k : doc_count;
    if (out_count < 0)
        out_count = 0;

    rank = (Rank *)xmalloc(sizeof(Rank) *
                           (out_count > 0 && out_count < doc_count / 2 ?
                            out_count : (doc_count > 0 ? doc_count : 1)));

    if (out_count > 0 && out_count < doc_count / 2) {
        int heap_size = 0;

        for (int i = 0; i < doc_count; i++) {
            Rank cur;
            cur.idx = i;
            cur.score = (alpha != 0.0 ? alpha * sem_score[i] : 0.0) +
                        (beta != 0.0 ? beta * struct_score(query_st, query_inv_norm, &docs[i])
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

        qsort(rank, out_count, sizeof(Rank), cmp_rank);
    } else {
        for (int i = 0; i < doc_count; i++) {
            rank[i].idx = i;
            rank[i].score = (alpha != 0.0 ? alpha * sem_score[i] : 0.0) +
                            (beta != 0.0 ? beta * struct_score(query_st, query_inv_norm, &docs[i])
                                         : 0.0);
        }

        qsort(rank, doc_count, sizeof(Rank), cmp_rank);
    }

    for (int i = 0; i < out_count; i++)
        print_sentence(&docs[rank[i].idx]);

    return 0;
}

