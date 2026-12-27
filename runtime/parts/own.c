/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/own.c: WHERE A WORD OF THE RUNTIME THAT EACH THREAD HAS ITS OWN OF
 * LIVES, and how it is declared (defects 3496, 3512 and 3527, 2026-12-27).
 * Included first, before `parts/panic.c`, since almost every part declares one;
 * `parts/own_record.c`, included last, lays them out.
 *
 * ONE SPELLING, SO THAT IT IS DECIDED IN ONE PLACE. Until then each part wrote
 * `static _Thread_local` for itself, and where such a word lives, and how long,
 * is the system's to say. The `runtime` suite's rule 14
 * (`tests/harness/thread_words.hero`) refuses a word declared past these.
 *
 * WHY THE SYSTEM'S ANSWER WAS NOT ENOUGH. A C library lets go of what it kept
 * for a thread as the thread ends, from the destructor of a thread key or of a
 * thread-local of its own, and may call a function of the program there, or
 * resume one that waited inside C. Darwin gives the thread's thread-locals back
 * between two rounds of those destructors, and hands out zeroed ones at the next
 * read: a function resumed there went on with a record of its thread all zero,
 * and the program's C, which clang lets keep a thread-local's address across a
 * call, wrote through one given back. Linux and Windows keep them to the
 * thread's last instruction, and there whoever waits for a thread finds nothing
 * of them after it.
 *
 * SO A THREAD THIS PROGRAM OWNS HAS A RECORD, `HeroOwn`, in memory of the
 * runtime's own, mapped at its claim above its decision stack and given back by
 * whoever waits for the thread, once it is gone (`parts/own_record.c`). On
 * Darwin every word is in it, on Linux and Windows the few that whoever waits
 * must read (`HERO_THREAD_KEPT`), the others being thread-locals as before.
 *
 * A THREAD THE PROGRAM DOES NOT OWN HAS NONE: a library's own, and `main` until
 * its claim. Its words are the thread-locals they were, one record of them
 * (`hero_own_bare`), which the claim copies; so each reader finds there what it
 * found before, a zero or what the same thread wrote, and nothing is followed
 * that is not there. The readers that must ask whether there is a record at all
 * ask `hero_own_claimed`, which touches no thread-local: inside a signal, on a
 * thread nothing claimed, Darwin's first read of one allocates. */
typedef struct HeroOwn HeroOwn;
/* Whether any thread was claimed yet, `main` the first, at the program's first
 * line: C's constructors run before that. */
static _Atomic bool hero_own_any = false;
#if defined(HERO_CB_SWITCHED)
#if defined(__APPLE__)
/* The record named by two keys' slots, read as `heroes_runtime.h` reads its two
 * words'. The system empties a key's slot before it calls the key's destructor,
 * which puts it back (`hero_own_round`); in between the second names it still, so
 * a thread the program owns is never read as one it does not. Never inlined: a
 * thread with a record finds it in its slot. */
static __UINTPTR_TYPE__ hero_own_key = 0;
__attribute__((noinline, cold)) static HeroOwn *hero_own_spared(void);
__attribute__((always_inline)) static inline HeroOwn *hero_own_claimed(void) {
    __UINTPTR_TYPE__ slot = __atomic_load_n(&hero_own_key, __ATOMIC_RELAXED);
    HeroOwn *own = __builtin_expect(slot != 0, 1) ? (HeroOwn *)HERO_OWN_SLOTS[slot] : NULL;
    return __builtin_expect(own != NULL, 1) ? own : hero_own_spared();
}
#else
static _Thread_local HeroOwn *hero_own_at = NULL;
__attribute__((always_inline)) static inline HeroOwn *hero_own_claimed(void) { return hero_own_at; }
#endif
__attribute__((noinline, cold)) static HeroOwn *hero_own_else(void);
__attribute__((always_inline)) static inline HeroOwn *hero_own(void) {
    HeroOwn *own = hero_own_claimed();
    return __builtin_expect(own != NULL, 1) ? own : hero_own_else();
}
/* Whether the program owns the thread that asks. Inside a signal too. */
__attribute__((always_inline, unused)) static inline bool hero_thread_claimed(void) {
    return hero_own_claimed() != NULL;
}
#else
/* A target where no stack is switched has no record: its words are
 * thread-locals, and what the claim took goes back as the thread's function
 * ends (`hero_thread_over`). */
static _Thread_local bool hero_own_said = false;
__attribute__((unused)) static inline bool hero_thread_claimed(void) { return hero_own_said; }
#endif

/* A word whoever waits for the thread reads after it. */
#if defined(HERO_CB_SWITCHED)
#define HERO_THREAD_KEPT(type, name) __attribute__((always_inline)) inline __typeof__(type) *name##_at(void)
#define hero_cb_thread (*hero_cb_thread_at())
#define hero_kept_buffer (*hero_kept_buffer_at())
#define hero_lend_retired (*hero_lend_retired_at())
#define hero_signal_stack (*hero_signal_stack_at())
#define hero_stack_alt (*hero_stack_alt_at())
#define hero_stack_alt_size (*hero_stack_alt_size_at())
#else
#define HERO_THREAD_KEPT(type, name) _Thread_local type name
#endif

#if defined(__APPLE__)
/* Any other; one that begins at another value than zero, which
 * `hero_own_first` gives it; and one `heroes_runtime.h` declares, which the
 * program's C reads, in a slot of its own there and, before the keys are made,
 * here. */
#define HERO_THREAD_LOCAL(type, name) __attribute__((always_inline)) inline __typeof__(type) *name##_at(void)
#define HERO_THREAD_LOCAL_FROM(type, name, first)                            \
    __attribute__((always_inline)) inline __typeof__(type) *name##_at(void); \
    enum { name##_first = (first) }
#define HERO_THREAD_EXPORTED(type, name)            \
    static _Thread_local __typeof__(type) name##_bare; \
    void **name##_early(void) { return (void **)(void *)&name##_bare; } \
    __UINTPTR_TYPE__ name##_key = 0
/* Each by its name, in the parts' own order: a word declared and not named here
 * is no name at all, and one not in `parts/own_record.c`'s list has no place,
 * which clang says of both. */
#define hero_thread_number (*hero_thread_number_at())
#define hero_alloc_inside (*hero_alloc_inside_at())
#define hero_handle_eq_where (*hero_handle_eq_where_at())
#define hero_eq_queue (*hero_eq_queue_at())
#define hero_eq_len (*hero_eq_len_at())
#define hero_eq_cap (*hero_eq_cap_at())
#define hero_eq_running (*hero_eq_running_at())
#define hero_hash_depth (*hero_hash_depth_at())
#define hero_drop (*hero_drop_at())
#define hero_callback_mine (*hero_callback_mine_at())
#define hero_cb_held (*hero_cb_held_at())
#define hero_cb_crossings (*hero_cb_crossings_at())
#define hero_dir_names (*hero_dir_names_at())
#define hero_dir_count (*hero_dir_count_at())
#define hero_dir_room (*hero_dir_room_at())
#define hero_lend_retired_next (*hero_lend_retired_next_at())
#define hero_lend_inside (*hero_lend_inside_at())
#define hero_mail_dropping (*hero_mail_dropping_at())
#define hero_mail_marking (*hero_mail_marking_at())
#define hero_exit_asked (*hero_exit_asked_at())
#define hero_exit_status (*hero_exit_status_at())
#define hero_fs_why_code (*hero_fs_why_code_at())
#define hero_report_here (*hero_report_here_at())
#define hero_print_open (*hero_print_open_at())
#define hero_pour_kept (*hero_pour_kept_at())
#define hero_run_words (*hero_run_words_at())
#define hero_run_count (*hero_run_count_at())
#define hero_run_room (*hero_run_room_at())
#define hero_run_line (*hero_run_line_at())
#define hero_run_line_counted (*hero_run_line_counted_at())
#define hero_run_line_most (*hero_run_line_most_at())
#define hero_run_line_alone (*hero_run_line_alone_at())
#define hero_run_variables (*hero_run_variables_at())
#define hero_run_variable_count (*hero_run_variable_count_at())
#define hero_run_variable_room (*hero_run_variable_room_at())
#define hero_run_folder (*hero_run_folder_at())
#define hero_run_watched (*hero_run_watched_at())
#define hero_run_outgrew_code (*hero_run_outgrew_code_at())
#define hero_run_found_path (*hero_run_found_path_at())
#define hero_run_limit_seconds (*hero_run_limit_seconds_at())
#define hero_run_write_limit (*hero_run_write_limit_at())
#define hero_run_why_code (*hero_run_why_code_at())
#define hero_run_signal_code (*hero_run_signal_code_at())
#define hero_run_stream_code (*hero_run_stream_code_at())
#define hero_stack_telling (*hero_stack_telling_at())
#define hero_stack_lo (*hero_stack_lo_at())
#define hero_stack_hi (*hero_stack_hi_at())
#define hero_stack_walk_lo (*hero_stack_walk_lo_at())
#define hero_stack_walk_hi (*hero_stack_walk_hi_at())
#define hero_stack_forking (*hero_stack_forking_at())
#define hero_stack_alt_was (*hero_stack_alt_was_at())
#define hero_thread_is_home (*hero_thread_is_home_at())
#define hero_unwind_this (*hero_unwind_this_at())
#define hero_unwind_entering (*hero_unwind_entering_at())
#else
#define HERO_THREAD_LOCAL(type, name) _Thread_local type name
#define HERO_THREAD_LOCAL_FROM(type, name, first) _Thread_local type name = first
#if defined(HERO_OWN_WORD)
#define HERO_THREAD_EXPORTED(type, name) _Thread_local type name##_word
#else
#define HERO_THREAD_EXPORTED(type, name) _Thread_local type name
#endif
#endif
