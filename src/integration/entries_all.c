/* Both generated entry tables in one array: credited routines first, then the runtime infrastructure. */
#include "dispatcher.h"

#include <string.h>

size_t pr_ix_all_entries(pr_ix_entry *out, size_t cap)
{
    size_t n = pr_ix_generated_entry_count + pr_ix_runtime_entry_count;
    if (!out || cap < n)
        return 0u;
    memcpy(out, pr_ix_generated_entries, pr_ix_generated_entry_count * sizeof *out);
    memcpy(out + pr_ix_generated_entry_count, pr_ix_runtime_entries, pr_ix_runtime_entry_count * sizeof *out);
    return n;
}
