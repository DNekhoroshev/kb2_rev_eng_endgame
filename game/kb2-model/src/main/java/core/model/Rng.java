package core.model;

import java.util.Random;

/** Аналог {@code Random(n)} Borland Pascal: число из [0, n), n берётся по модулю 65536. */
@FunctionalInterface
public interface Rng {
    int random(long n);

    static Rng seeded(long seed) {
        Random r = new Random(seed);
        return n -> {
            int m = (int) (n & 0xFFFF);
            return m == 0 ? 0 : r.nextInt(m);
        };
    }
}
