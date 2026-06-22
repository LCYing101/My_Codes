#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRIE_ALPHA 38
#define STOP_TRIE_NODE_CAP 2304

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
static TrieNode stop_node_pool[STOP_TRIE_NODE_CAP];
static Sentence *docs = NULL;
static int doc_count = 0;
static int doc_cap = 0;
static char *document_buf = NULL;

static Trie query_trie;
static Trie sent_trie;
static int *query_freq = NULL;
static int *query_doc_seen = NULL;
static int query_count = 0;
static int query_cap = 0;
static double query_norm_sq = 0.0;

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

static void init_char_tables(void)
{
    for (int i = 0; i < 256; i++) {
        lower_tab[i] = (unsigned char)i;
        trie_tab[i] = 37;
    }

    space_tab[' '] = space_tab['\f'] = space_tab['\n'] = 1;
    space_tab['\r'] = space_tab['\t'] = space_tab['\v'] = 1;

    for (int c = '!'; c <= '/'; c++)
        punct_tab[c] = 1;
    for (int c = ':'; c <= '@'; c++)
        punct_tab[c] = 1;
    for (int c = '['; c <= '`'; c++)
        punct_tab[c] = 1;
    for (int c = '{'; c <= '~'; c++)
        punct_tab[c] = 1;

    for (int c = 'A'; c <= 'Z'; c++) {
        lower_tab[c] = (unsigned char)(c + 'a' - 'A');
        upper_tab[c] = 1;
    }
    for (int c = 'a'; c <= 'z'; c++) {
        trie_tab[c] = (unsigned char)(c - 'a');
        trie_tab[c - 'a' + 'A'] = (unsigned char)(c - 'a');
    }
    for (int c = '0'; c <= '9'; c++)
    {
        trie_tab[c] = (unsigned char)(26 + c - '0');
        digit_tab[c] = 1;
    }
    trie_tab[(unsigned char)'\''] = 36;

    for (int i = 0; i < 256; i++)
        sep_tab[i] = (unsigned char)(space_tab[i] || (punct_tab[i] && i != '\''));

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
        t->node = (TrieNode *)xrealloc(t->node, sizeof(TrieNode) * (size_t)t->cap);
        memset(t->node + old, 0, sizeof(TrieNode) * (size_t)(t->cap - old));
    }

    id = t->size++;
    return id;
}

static void stop_trie_init(void)
{
    stop_trie.node = stop_node_pool;
    stop_trie.size = 1;
    stop_trie.cap = STOP_TRIE_NODE_CAP;
}

static void sent_trie_reset(void)
{
    if (sent_trie.node == NULL) {
        trie_init(&sent_trie, 1024);
        return;
    }

    if (sent_trie.size > 0)
        memset(sent_trie.node, 0, sizeof(TrieNode) * (size_t)sent_trie.size);
    sent_trie.size = 1;
}

static const char stop_words_data_0[] =
    "'d\n" "'ll\n" "'m\n" "'re\n" "'s\n" "'t\n" "'ve\n" "zt\n" "zz\n" "a\n" "a's\n"
    "able\n" "about\n" "above\n" "abst\n" "accordance\n" "according\n" "accordingly\n"
    "across\n" "act\n" "actually\n" "added\n" "adj\n" "adopted\n" "affected\n"
    "affecting\n" "affects\n" "after\n" "afterwards\n" "again\n" "against\n" "ah\n"
    "ain't\n" "all\n" "allow\n" "allows\n" "almost\n" "alone\n" "along\n" "already\n"
    "also\n" "although\n" "always\n" "am\n" "among\n" "amongst\n" "an\n" "and\n"
    "announce\n" "another\n" "any\n" "anybody\n" "anyhow\n" "anymore\n" "anyone\n"
    "anything\n" "anyway\n" "anyways\n" "anywhere\n" "apart\n" "apparently\n"
    "appear\n" "appreciate\n" "appropriate\n" "approximately\n" "are\n" "area\n"
    "areas\n" "aren\n" "aren't\n" "arent\n" "arise\n" "around\n" "as\n" "aside\n"
    "ask\n" "asked\n" "asking\n" "asks\n" "associated\n" "at\n" "auth\n" "available\n"
    "away\n" "awfully\n" "b\n" "back\n" "backed\n" "backing\n" "backs\n" "be\n"
    "became\n" "because\n" "become\n" "becomes\n" "becoming\n" "been\n" "before\n"
    "beforehand\n" "began\n" "begin\n" "beginning\n" "beginnings\n" "begins\n"
    "behind\n" "being\n" "beings\n" "believe\n" "below\n" "beside\n" "besides\n"
    "best\n" "better\n" "between\n" "beyond\n" "big\n" "biol\n" "both\n" "brief\n"
    "briefly\n" "but\n" "by\n" "c\n" "c'mon\n" "c's\n" "ca\n" "came\n" "can\n"
    "can't\n" "cannot\n" "cant\n" "case\n" "cases\n" "cause\n" "causes\n" "certain\n"
    "certainly\n" "changes\n" "clear\n" "clearly\n" "co\n" "com\n" "come\n" "comes\n"
    "concerning\n" "consequently\n" "consider\n" "considering\n" "contain\n"
    "containing\n" "contains\n" "corresponding\n" "could\n" "couldn't\n" "couldnt\n"
    "course\n" "currently\n" "d\n" "date\n" "definitely\n" "describe\n" "described\n"
    "despite\n" "did\n" "didn't\n" "differ\n" "different\n" "differently\n" "discuss\n"
    "do\n" "does\n" "doesn't\n" "doing\n" "don't\n" "done\n" "down\n" "downed\n"
    "downing\n" "downs\n" "downwards\n" "due\n" "during\n" "e\n" "each\n" "early\n"
    "ed\n" "edu\n" "effect\n" "eg\n" "eight\n" "eighty\n" "either\n" "else\n"
    "elsewhere\n" "end\n" "ended\n" "ending\n" "ends\n" "enough\n" "entirely\n"
    "especially\n" "et\n" "et-al\n" "etc\n" "even\n" "evenly\n" "ever\n" "every\n"
    "everybody\n" "everyone\n" "everything\n" "everywhere\n" "ex\n" "exactly\n"
    "example\n" "except\n" "f\n" "face\n" "faces\n" "fact\n" "facts\n" "far\n"
    "felt\n" "few\n" "ff\n" "fifth\n" "find\n" "finds\n" "first\n" "five\n" "fix\n"
    "followed\n" "following\n" "follows\n" "for\n" "former\n" "formerly\n" "forth\n"
    "found\n" "four\n" "from\n" "full\n" "fully\n" "further\n" "furthered\n"
    "furthering\n" "furthermore\n" "furthers\n" "g\n" "gave\n" "general\n"
    "generally\n" "get\n" "gets\n" "getting\n" "give\n" "given\n" "gives\n" "giving\n"
    "go\n" "goes\n" "going\n" "gone\n" "good\n" "goods\n" "got\n" "gotten\n"
    "great\n" "greater\n" "greatest\n" "greetings\n" "group\n" "grouped\n" "grouping\n"
    "groups\n" "h\n" "had\n" "hadn't\n" "happens\n" "hardly\n" "has\n" "hasn't\n"
    "have\n" "haven't\n" "having\n" "he\n" "he's\n" "hed\n" "hello\n" "help\n"
    "hence\n" "her\n" "here\n" "here's\n" "hereafter\n" "hereby\n" "herein\n"
    "heres\n" "hereupon\n" "hers\n" "herself\n" "hes\n" "hi\n" "hid\n" "high\n"
    "higher\n" "highest\n" "him\n" "himself\n" "his\n" "hither\n" "home\n"
    "hopefully\n" "how\n" "howbeit\n" "however\n" "hundred\n" "i\n" "i'd\n" "i'll\n"
    "i'm\n" "i've\n" "id\n" "ie\n" "if\n" "ignored\n" "im\n" "immediate\n"
    "immediately\n" "importance\n" "important\n" "in\n" "inasmuch\n" "inc\n"
    "include\n" "indeed\n" "index\n" "indicate\n" "indicated\n" "indicates\n"
    "information\n" "inner\n" "insofar\n" "instead\n" "interest\n" "interested\n"
    "interesting\n" "interests\n" "into\n" "invention\n" "inward\n" "is\n" "isn't\n"
    "it\n" "it'd\n" "it'll\n" "it's\n" "itd\n" "its\n" "itself\n" "j\n" "just\n"
    "k\n" "keep\n" "keeps\n" "kept\n" "keys\n" "kg\n" "kind\n" "km\n" "knew\n"
    "know\n" "known\n" "knows\n" "l\n" "large\n" "largely\n" "last\n" "lately\n"
    "later\n" "latest\n" "latter\n" "latterly\n" "least\n" "less\n" "lest\n" "let\n"
    "let's\n" "lets\n" "like\n" "liked\n" "likely\n" "line\n" "little\n" "long\n"
    "longer\n" "longest\n" "look\n" "looking\n" "looks\n" "ltd\n" "m\n" "made\n"
    "mainly\n" "make\n" "makes\n" "making\n" "man\n" "many\n" "may\n" "maybe\n"
    "me\n" "mean\n" "means\n" "meantime\n" "meanwhile\n" "member\n" "members\n"
    "men\n" "merely\n" "mg\n" "might\n" "million\n" "miss\n" "ml\n" "more\n"
    "moreover\n" "most\n" "mostly\n" "mr\n" "mrs\n" "much\n" "mug\n" "must\n" "my\n"
    "myself\n";

static const char stop_words_data_1[] =
    "n\n" "n't\n" "na\n" "name\n" "namely\n" "nay\n" "nd\n" "near\n"
    "nearly\n" "necessarily\n" "necessary\n" "need\n" "needed\n" "needing\n" "needs\n"
    "neither\n" "never\n" "nevertheless\n" "new\n" "newer\n" "newest\n" "next\n"
    "nine\n" "ninety\n" "no\n" "nobody\n" "non\n" "none\n" "nonetheless\n" "noone\n"
    "nor\n" "normally\n" "nos\n" "not\n" "noted\n" "nothing\n" "novel\n" "now\n"
    "nowhere\n" "number\n" "numbers\n" "o\n" "obtain\n" "obtained\n" "obviously\n"
    "of\n" "off\n" "often\n" "oh\n" "ok\n" "okay\n" "old\n" "older\n" "oldest\n"
    "omitted\n" "on\n" "once\n" "one\n" "ones\n" "only\n" "onto\n" "open\n"
    "opened\n" "opening\n" "opens\n" "or\n" "ord\n" "order\n" "ordered\n" "ordering\n"
    "orders\n" "other\n" "others\n" "otherwise\n" "ought\n" "our\n" "ours\n"
    "ourselves\n" "out\n" "outside\n" "over\n" "overall\n" "owing\n" "own\n" "p\n"
    "page\n" "pages\n" "part\n" "parted\n" "particular\n" "particularly\n" "parting\n"
    "parts\n" "past\n" "per\n" "perhaps\n" "place\n" "placed\n" "places\n" "please\n"
    "plus\n" "point\n" "pointed\n" "pointing\n" "points\n" "poorly\n" "possible\n"
    "possibly\n" "potentially\n" "pp\n" "predominantly\n" "present\n" "presented\n"
    "presenting\n" "presents\n" "presumably\n" "previously\n" "primarily\n" "probably\n"
    "problem\n" "problems\n" "promptly\n" "proud\n" "provides\n" "put\n" "puts\n"
    "q\n" "que\n" "quickly\n" "quite\n" "qv\n" "r\n" "ran\n" "rather\n" "rd\n"
    "re\n" "readily\n" "really\n" "reasonably\n" "recent\n" "recently\n" "ref\n"
    "refs\n" "regarding\n" "regardless\n" "regards\n" "related\n" "relatively\n"
    "research\n" "respectively\n" "resulted\n";

static const char stop_words_data_2[] =
    "resulting\n" "results\n" "right\n"
    "room\n" "rooms\n" "run\n" "s\n" "said\n" "same\n" "saw\n" "say\n" "saying\n"
    "says\n" "sec\n" "second\n" "secondly\n" "seconds\n" "section\n" "see\n"
    "seeing\n" "seem\n" "seemed\n" "seeming\n" "seems\n" "seen\n" "sees\n" "self\n"
    "selves\n" "sensible\n" "sent\n" "serious\n" "seriously\n" "seven\n" "several\n"
    "shall\n" "she\n" "she'll\n" "shed\n" "shes\n" "should\n" "shouldn't\n" "show\n"
    "showed\n" "showing\n" "shown\n" "showns\n" "shows\n" "side\n" "sides\n"
    "significant\n" "significantly\n" "similar\n" "similarly\n" "since\n" "six\n"
    "slightly\n" "small\n" "smaller\n" "smallest\n" "so\n" "some\n" "somebody\n"
    "somehow\n" "someone\n" "somethan\n" "something\n" "sometime\n" "sometimes\n"
    "somewhat\n" "somewhere\n" "soon\n" "sorry\n" "specifically\n" "specified\n"
    "specify\n" "specifying\n" "state\n" "states\n" "still\n" "stop\n" "strongly\n"
    "sub\n" "substantially\n" "successfully\n" "such\n" "sufficiently\n" "suggest\n"
    "sup\n" "sure\n" "t\n" "t's\n" "take\n" "taken\n" "taking\n" "tell\n" "tends\n"
    "th\n" "than\n" "thank\n" "thanks\n" "thanx\n" "that\n" "that'll\n" "that's\n"
    "that've\n" "thats\n" "the\n" "their\n" "theirs\n" "them\n" "themselves\n"
    "then\n" "thence\n" "there\n" "there'll\n" "there's\n" "there've\n" "thereafter\n"
    "thereby\n" "thered\n" "therefore\n" "therein\n" "thereof\n" "therere\n" "theres\n"
    "thereto\n" "thereupon\n" "these\n" "they\n" "they'd\n" "they'll\n" "they're\n"
    "they've\n" "theyd\n" "theyre\n" "thing\n" "things\n" "think\n" "thinks\n"
    "third\n" "this\n" "thorough\n" "thoroughly\n" "those\n" "thou\n" "though\n"
    "thoughh\n" "thought\n" "thoughts\n" "thousand\n" "three\n" "throug\n" "through\n"
    "throughout\n" "thru\n" "thus\n" "til\n" "tip\n" "to\n" "today\n" "together\n"
    "too\n" "took\n" "toward\n" "towards\n" "tried\n" "tries\n" "truly\n" "try\n"
    "trying\n" "ts\n" "turn\n" "turned\n" "turning\n" "turns\n" "twice\n" "two\n"
    "u\n" "un\n" "under\n" "unfortunately\n" "unless\n" "unlike\n" "unlikely\n"
    "until\n" "unto\n" "up\n" "upon\n" "ups\n" "us\n" "use\n" "used\n" "useful\n"
    "usefully\n" "usefulness\n" "uses\n" "using\n" "usually\n" "uucp\n" "v\n"
    "value\n" "various\n" "very\n" "via\n" "viz\n" "vol\n" "vols\n" "vs\n" "w\n"
    "want\n" "wanted\n" "wanting\n" "wants\n" "was\n" "wasn't\n" "way\n" "ways\n"
    "we\n" "we'd\n" "we'll\n" "we're\n" "we've\n" "wed\n" "welcome\n" "well\n"
    "wells\n" "went\n" "were\n" "weren't\n" "what\n" "what'll\n" "what's\n"
    "whatever\n" "whats\n" "when\n" "whence\n" "whenever\n" "where\n" "where's\n"
    "whereafter\n" "whereas\n" "whereby\n" "wherein\n" "wheres\n" "whereupon\n"
    "wherever\n" "whether\n" "which\n" "while\n" "whim\n" "whither\n" "who\n"
    "who'll\n" "who's\n" "whod\n" "whoever\n" "whole\n" "whom\n" "whomever\n" "whos\n"
    "whose\n" "why\n" "widely\n" "will\n" "willing\n" "wish\n" "with\n" "within\n"
    "without\n" "won't\n" "wonder\n" "words\n" "work\n" "worked\n" "working\n"
    "works\n" "world\n" "would\n" "wouldn't\n" "www\n" "x\n" "y\n" "year\n" "years\n"
    "yes\n" "yet\n" "you\n" "you'd\n" "you'll\n" "you're\n" "you've\n" "youd\n"
    "young\n" "younger\n" "youngest\n" "your\n" "youre\n" "yours\n" "yourself\n"
    "yourselves\n" "z\n" "zero\n" "zt\n" "zz\n";

static const char *const stop_words_blocks[] = {
    stop_words_data_0,
    stop_words_data_1,
    stop_words_data_2
};

static void load_stop_words(void)
{
    for (int b = 0; b < 3; b++) {
        const char *p = stop_words_blocks[b];
        int state = 0;

        for (; *p != '\0'; p++) {
            if (*p == '\n') {
                stop_trie.node[state].val = 1;
                state = 0;
            } else {
                int k = trie_tab[(unsigned char)*p];
                int next = stop_trie.node[state].child[k];
                if (next == 0) {
                    next = trie_new_node(&stop_trie);
                    stop_trie.node[state].child[k] = next;
                }
                state = next;
            }
        }
    }
}

static int query_get_or_add_range(const char *word, int len)
{
    int p = 0;

    for (int i = 0; i < len; i++) {
        int k = trie_tab[lower_tab[(unsigned char)word[i]]];
        int next = query_trie.node[p].child[k];
        if (next == 0) {
            next = trie_new_node(&query_trie);
            query_trie.node[p].child[k] = next;
        }
        p = next;
    }

    if (query_trie.node[p].val == 0) {
        if (query_count == query_cap) {
            query_cap = query_cap == 0 ? 16 : query_cap * 2;
            query_freq = (int *)xrealloc(query_freq, sizeof(int) * (size_t)query_cap);
            query_doc_seen = (int *)xrealloc(query_doc_seen, sizeof(int) * (size_t)query_cap);
        }
        query_trie.node[p].val = ++query_count;
        query_freq[query_count - 1] = 0;
        query_doc_seen[query_count - 1] = 0;
    }

    return query_trie.node[p].val - 1;
}

static int query_find_by_state(int ok, int state)
{
    if (ok && state != 0 && query_trie.node[state].val != 0)
        return query_trie.node[state].val - 1;
    return -1;
}

static int sent_get_or_add_range(const char *word, int len)
{
    int p = 0;

    for (int i = 0; i < len; i++) {
        int k = trie_tab[lower_tab[(unsigned char)word[i]]];
        int next = sent_trie.node[p].child[k];
        if (next == 0) {
            next = trie_new_node(&sent_trie);
            sent_trie.node[p].child[k] = next;
        }
        p = next;
    }

    return ++sent_trie.node[p].val;
}

static void finish_norm_word(const char *text, int begin, int len,
                             int stop_ok, int stop_state,
                             double *doc_norm_sq)
{
    int count;

    if (stop_ok && stop_trie.node[stop_state].val != 0)
        return;

    count = sent_get_or_add_range(text + begin, len);
    *doc_norm_sq += (double)(2 * count - 1);
}

static double compute_doc_norm_sq(const char *text, int len)
{
    int in_word = 0;
    int begin = 0;
    int word_len = 0;
    int stop_state = 0;
    int stop_ok = 1;
    double doc_norm_sq = 0.0;

    sent_trie_reset();

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)text[i];

        if (sep_tab[c]) {
            if (in_word) {
                finish_norm_word(text, begin, word_len, stop_ok, stop_state,
                                 &doc_norm_sq);
                in_word = 0;
            }
        } else {
            int k = trie_tab[lower_tab[c]];

            if (!in_word) {
                in_word = 1;
                begin = i;
                word_len = 0;
                stop_state = 0;
                stop_ok = 1;
            }

            word_len++;
            if (stop_ok) {
                int next = stop_trie.node[stop_state].child[k];
                if (next != 0)
                    stop_state = next;
                else
                    stop_ok = 0;
            }
        }
    }

    if (in_word)
        finish_norm_word(text, begin, word_len, stop_ok, stop_state,
                         &doc_norm_sq);

    return doc_norm_sq;
}

static void normalize_struct_unit(double st[7])
{
    double min_v = st[0];
    double max_v = st[0];
    double sum = 0.0;

    for (int i = 1; i < 7; i++) {
        if (st[i] < min_v)
            min_v = st[i];
        if (st[i] > max_v)
            max_v = st[i];
    }

    if (max_v > min_v) {
        double inv_range = 1.0 / (max_v - min_v);
        for (int i = 0; i < 7; i++) {
            st[i] = (st[i] - min_v) * inv_range;
            sum += st[i] * st[i];
        }
    } else {
        for (int i = 0; i < 7; i++)
            st[i] = 0.0;
        return;
    }

    if (sum > 0.0) {
        double inv_norm = 1.0 / sqrt(sum);
        for (int i = 0; i < 7; i++)
            st[i] *= inv_norm;
    }
}

static void finish_query_word(const char *text, int begin, int len,
                              int stop_ok, int stop_state)
{
    int qid;

    if (stop_ok && stop_trie.node[stop_state].val != 0)
        return;

    qid = query_get_or_add_range(text + begin, len);
    query_freq[qid]++;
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

    if (need_struct && stop_ok && stop_trie.node[stop_state].val != 0)
        return;

    if (need_struct) {
        (*word_count)++;
        *sum_len += len;
        *sum_len_sq += (double)len * len;
        *sum_vowel_ratio += (double)vowels / len;
    }

    if (!need_sem)
        return;

    qid = query_find_by_state(query_ok, query_state);
    if (qid >= 0) {
        *raw_dot += query_freq[qid];
        if (query_doc_seen[qid] == 0) {
            query_doc_seen[qid] = 1;
            query_norm_sq += (double)query_freq[qid] * query_freq[qid];
        }
    }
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
            int k = trie_tab[lower_tab[c]];

            if (!in_word) {
                in_word = 1;
                begin = i;
                word_len = 0;
                stop_state = 0;
                stop_ok = 1;
            }

            word_len++;
            if (stop_ok) {
                int next = stop_trie.node[stop_state].child[k];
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

static double process_doc_text(const char *text, int len,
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

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)text[i];

        if (need_struct) {
            valid_chars += !space_tab[c];
            punct_count += punct_tab[c];
            upper_count += upper_tab[c];
            digit_count += digit_tab[c];
        }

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
            int k = trie_tab[lc];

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
                int next = stop_trie.node[stop_state].child[k];
                if (next != 0)
                    stop_state = next;
                else
                    stop_ok = 0;
            }

            if (need_sem && query_ok) {
                int next = query_trie.node[query_state].child[k];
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
            normalize_struct_unit(st);
        }
    }

    if (need_sem && raw_dot > 0.0) {
        double doc_norm_sq = compute_doc_norm_sq(text, len);
        if (doc_norm_sq > 0.0)
            return raw_dot / sqrt(doc_norm_sq);
    }
    return 0.0;
}

static char *read_whole_file(const char *name, long *out_size)
{
    FILE *fp = fopen(name, "rb");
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

static void add_document_sentence(const char *start, int len,
                                  int need_sem, int need_struct)
{
    Sentence *s;

    ensure_doc_capacity();
    s = &docs[doc_count];
    s->text = start;
    s->len = len;
    s->sem = 0.0;

    s->sem = process_doc_text(start, len, need_sem, need_struct, s->st);
    doc_count++;
}

static void load_document(int need_sem, int need_struct)
{
    long size = 0;
    int start = -1;

    document_buf = read_whole_file("document.txt", &size);
    if (document_buf == NULL)
        return;

    if (doc_cap == 0) {
        long estimate = size / 32 + 16;
        if (estimate < 1024)
            estimate = 1024;
        if (estimate > 1000000)
            estimate = 1000000;
        doc_cap = (int)estimate;
        docs = (Sentence *)xmalloc(sizeof(Sentence) * (size_t)doc_cap);
    }

    for (long i = 0; i < size; i++) {
        unsigned char c = (unsigned char)document_buf[i];

        if (start < 0) {
            if (space_tab[c])
                continue;
            start = (int)i;
        }

        if (c == '.' || c == '?' || c == '!' || c == '\n') {
            add_document_sentence(document_buf + start, (int)i - start + 1,
                                  need_sem, need_struct);
            start = -1;
        }
    }

    if (start >= 0)
        add_document_sentence(document_buf + start, (int)size - start,
                              need_sem, need_struct);
}

static char *read_query_line(int *out_len)
{
    static char buf[8192];
    int len = 0;
    int ch;

    while (len + 1 < (int)sizeof(buf) && (ch = getchar()) != EOF && ch != '\n')
        buf[len++] = (char)ch;
    if (len > 0 && buf[len - 1] == '\r')
        len--;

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
    int val = 0;
    int neg = 0;

    do {
        ch = getchar();
    } while (ch != EOF && space_tab[(unsigned char)ch]);

    if (ch == '-') {
        neg = 1;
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
    int query_len = 0;
    double alpha = 0.0;
    double beta;
    int k = 0;
    int need_sem;
    int need_struct;
    int out_count;
    double query_st[7] = {0.0};
    Rank *rank = NULL;
    int use_heap;

    init_char_tables();

    query = read_query_line(&query_len);
    alpha = read_double_fast();
    k = read_int_fast();

    beta = 1.0 - alpha;
    need_sem = alpha != 0.0;
    need_struct = beta != 0.0;

    stop_trie_init();
    load_stop_words();

    if (need_sem) {
        trie_init(&query_trie, 64);
        process_query_text(query, query_len);
        if (query_count == 0)
            need_sem = 0;
    }

    load_document(need_sem, need_struct);

    if (need_struct)
        process_doc_text(query, query_len, 0, 1, query_st);

    if (need_sem && query_norm_sq > 0.0) {
        double inv_q_norm = 1.0 / sqrt(query_norm_sq);
        for (int i = 0; i < doc_count; i++)
            docs[i].sem *= inv_q_norm;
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
                        (need_struct ? beta * struct_dot(query_st, docs[i].st) : 0.0);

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
                            (need_struct ? beta * struct_dot(query_st, docs[i].st) : 0.0);
        }

        qsort(rank, (size_t)doc_count, sizeof(Rank), cmp_rank);
    }

    for (int i = 0; i < out_count; i++)
        print_sentence(&docs[rank[i].idx]);

    return 0;
}
