/* fixedbugs-3527-c-that-shows-a-node-as-its-thread-ends.h: a library that takes over a node a thread of the program's
 * opened, and shows it to the program's function once more as the thread ends, by the keys of the header of defect
 * 3512's cases, before it closes it. */
#include "fixedbugs-3512-c-that-calls-back-as-a-thread-ends.h"
struct f3527_node {
    int64_t n;
};
typedef int64_t (*f3527_node_cb)(struct f3527_node *);
static f3527_node_cb f3527_node_call;
static struct f3527_node *f3527_node_open(int64_t n) {
    struct f3527_node *h = (struct f3527_node *)malloc(sizeof *h);
    if (h == NULL) abort();
    h->n = n;
    return h;
}
static void f3527_node_close(struct f3527_node *h) { free(h); }
static int64_t f3527_node_value(struct f3527_node *h) { return h->n; }
static int64_t f3527_node_shown(int64_t at) {
    struct f3527_node *h = (struct f3527_node *)(intptr_t)at;
    int64_t seen = f3527_node_call(h);
    free(h);
    return seen;
}
static int64_t f3527_node_keep(struct f3527_node *h, f3527_node_cb cb) {
    int64_t n = h->n;
    f3527_node_call = cb;
    (void)f3512_at_end(f3527_node_shown, (int64_t)(intptr_t)h, 1);
    return n;
}
static int64_t f3527_node_seen(void) { return f3512_answered(); }
