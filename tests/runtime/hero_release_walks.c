/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * tests/runtime/hero_release_walks.c — which containers `runtime/parts/array.c`
 * and `runtime/parts/map.c` walk as they let go of them, and how many of their
 * elements they drop (defect 3521).
 *
 * COMPILED AND RUN BY THE NET'S `runtime` SUITE ALONE
 * (`tests/harness/release_walks.hero`), linked with `runtime/runtime.c` as a
 * program is, never by a program's build. It says one line for each answer
 * that is wrong and ends 1, or says `released` and ends 0.
 *
 * NO CLOCK. A walk that calls a `drop` which does nothing leaves no trace a
 * program can read, so the container is made one no walk comes back from: its
 * count is written over, 2^62 elements or 2^40 buckets, once its block is made
 * and before its last reference goes. A release that asks the descriptor never
 * reads the count and answers at once; one that walks calls `drop` for
 * centuries, or reads the buckets' states past the block's end. Where an
 * element owns something the walk is owed, and there each drop is counted.
 */
#include "heroes_runtime.h"

#include <stdio.h>
#include <string.h>

static int64_t dropped = 0;
static int wrong = 0;

static void say(const char *what, int64_t want, int64_t got) {
    if (want == got) return;
    printf("%s: %lld owed, %lld seen\n", what, (long long)want, (long long)got);
    wrong = 1;
}

static void copy_word(void *dst, const void *src) { memcpy(dst, src, sizeof(int64_t)); }
static void drop_counted(void *elem) {
    (void)elem;
    dropped += 1;
}
static bool eq_word(const void *a, const void *b) { return memcmp(a, b, sizeof(int64_t)) == 0; }
static uint64_t hash_word(const void *elem) {
    int64_t v;
    memcpy(&v, elem, sizeof v);
    return (uint64_t)v;
}

/* An element that owns something, its drops counted, and one of a program's
 * own that owns nothing, as `emit/descriptors.hero` writes it. */
static const HeroDesc counted = {sizeof(int64_t), copy_word, drop_counted, eq_word, hash_word};
static const HeroDesc plain = {sizeof(int64_t), copy_word, hero_drop_nothing, eq_word, hash_word};

/* An array of three elements that own nothing, let go under a count no walk
 * ends. The bytes are zero, a value of every one of these types. */
static void lets_go_of_array(const char *what, const HeroDesc *elem) {
    static const _Alignas(16) unsigned char zeros[64];
    int64_t before = hero_runtime_live();
    HeroArrayHeader *a = hero_array_new(elem, 3);
    for (int i = 0; i < 3; i++) hero_array_push_owned(&a, zeros);
    a->len = INT64_C(1) << 62;
    hero_array_decref(a);
    say(what, before, hero_runtime_live());
}

static HeroMapHeader *map_of(const HeroDesc *key, const HeroDesc *val, int64_t entries) {
    HeroMapHeader *m = hero_map_new(key, val, entries);
    for (int64_t i = 0; i < entries; i++) hero_map_put(m, &i, &i);
    return m;
}

static void lets_go_of_map(const char *what, const HeroDesc *key, const HeroDesc *val, int64_t owed) {
    int64_t before = hero_runtime_live();
    HeroMapHeader *m = map_of(key, val, 5);
    dropped = 0;
    hero_map_decref(m);
    say(what, owed, dropped);
    say("blocks after a map", before, hero_runtime_live());
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    lets_go_of_array("[i64]", &hero_desc_int);
    lets_go_of_array("[i8]", &hero_desc_i8);
    lets_go_of_array("[i16]", &hero_desc_i16);
    lets_go_of_array("[i32]", &hero_desc_i32);
    lets_go_of_array("[u8]", &hero_desc_u8);
    lets_go_of_array("[u16]", &hero_desc_u16);
    lets_go_of_array("[u32]", &hero_desc_u32);
    lets_go_of_array("[u64]", &hero_desc_u64);
    lets_go_of_array("[f32]", &hero_desc_f32);
    lets_go_of_array("[f64]", &hero_desc_f64);
    lets_go_of_array("[bool]", &hero_desc_bool);
    lets_go_of_array("an array of functions", &hero_desc_func);
    lets_go_of_array("an array of threads", &hero_desc_thread);
    lets_go_of_array("an array of a record that owns nothing", &plain);

    /* A map of neither: its buckets are never looked at. */
    int64_t before = hero_runtime_live();
    HeroMapHeader *m = map_of(&hero_desc_int, &plain, 5);
    m->cap = INT64_C(1) << 40;
    hero_map_decref(m);
    say("{i64: a record that owns nothing}", before, hero_runtime_live());

    /* And what owns something is dropped, each once: an array's elements, a
     * map's keys alone, its values alone, and both. */
    HeroArrayHeader *a = hero_array_new(&counted, 5);
    int64_t one = 1;
    for (int i = 0; i < 5; i++) hero_array_push_owned(&a, &one);
    dropped = 0;
    hero_array_decref(a);
    say("an array of five that own something", 5, dropped);
    lets_go_of_map("a map of five keys that own something", &counted, &plain, 5);
    lets_go_of_map("a map of five values that own something", &plain, &counted, 5);
    lets_go_of_map("a map of five of both", &counted, &counted, 10);

    /* An array of arrays is walked, and each inner one let go with no walk. */
    HeroArrayHeader *outer = hero_array_new(&hero_desc_array, 2);
    for (int i = 0; i < 2; i++) {
        HeroArrayHeader *inner = hero_array_new(&hero_desc_u8, 4);
        hero_array_push_owned(&outer, &inner);
        hero_array_decref(inner);
        inner->len = INT64_C(1) << 62;
    }
    hero_array_decref(outer);

    hero_runtime_check_leaks();
    if (wrong) return 1;
    printf("released\n");
    return 0;
}
