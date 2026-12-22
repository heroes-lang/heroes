/* Run a command with no task-level Mach exception handler, so a crash in it
   (or in any child) is not sent to a handler the parent process installed.
   `noexc --show` lists the handlers this process inherited. */
#include <mach/mach.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
    exception_mask_t masks[EXC_TYPES_COUNT];
    exception_handler_t ports[EXC_TYPES_COUNT];
    exception_behavior_t behaviours[EXC_TYPES_COUNT];
    thread_state_flavor_t flavours[EXC_TYPES_COUNT];
    mach_msg_type_number_t count = EXC_TYPES_COUNT;
    if (argc < 2 || strcmp(argv[1], "--show") == 0) {
        kern_return_t kr = task_get_exception_ports(mach_task_self(), EXC_MASK_ALL | EXC_MASK_CRASH | EXC_MASK_CORPSE_NOTIFY,
            masks, &count, ports, behaviours, flavours);
        if (kr != KERN_SUCCESS) { fprintf(stderr, "noexc: get failed %d\n", kr); return 2; }
        int set = 0;
        for (mach_msg_type_number_t i = 0; i < count; i++)
            if (MACH_PORT_VALID(ports[i])) { printf("mask 0x%x: handler set\n", masks[i]); set++; }
        printf("%d handler(s) set\n", set);
        return 0;
    }
    kern_return_t kr = task_set_exception_ports(mach_task_self(), EXC_MASK_ALL | EXC_MASK_CRASH | EXC_MASK_CORPSE_NOTIFY,
        MACH_PORT_NULL, EXCEPTION_DEFAULT, THREAD_STATE_NONE);
    if (kr != KERN_SUCCESS) { fprintf(stderr, "noexc: set failed %d\n", kr); return 125; }
    execvp(argv[1], argv + 1);
    perror("noexc: execvp");
    return 127;
}
