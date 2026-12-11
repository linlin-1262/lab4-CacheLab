/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int all_blocks_fit(uint32_t stride, int count)
{
    cache_flush();

    for (int i = 0; i < count; ++i)
        cache_load((uint32_t)i * stride);

    for (int i = 0; i < count; ++i) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }

    return 1;
}

static int detect_policy(uint32_t stride, int E)
{
    int saw_hit = 0;
    int saw_miss = 0;

    for (int trial = 0; trial < 384; ++trial) {
        cache_flush();

        for (int i = 0; i < E; ++i)
            cache_load((uint32_t)i * stride);

        cache_load(0);
        cache_load((uint32_t)E * stride);

        if (cache_load(0))
            saw_hit = 1;
        else
            saw_miss = 1;

        if (saw_hit && saw_miss)
            return POLICY_RANDOM;
    }

    return saw_hit ? POLICY_LRU : POLICY_FIFO;
}

void solve(void)
{
    int b = 0;
    cache_flush();
    cache_load(0);
    while (b < 7 && cache_load(1u << b))
        ++b;

    uint32_t same_set_stride = 1u << (b + 9);
    int E = 1;
    while (E < 16 && all_blocks_fit(same_set_stride, E + 1))
        ++E;

    int s = 1;
    while (s < 9 && all_blocks_fit(1u << (b + s), E + 1))
        ++s;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = POLICY_LRU;
    if (E > 1)
        policy = detect_policy(1u << (b + s), E);

    report(b, s, E, policy, write_allocate);
}
