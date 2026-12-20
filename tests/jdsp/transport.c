// Windows unit test. Uses the real filter and consumer without an endpoint.
#include <assert.h>
#include "../../runtime/jdsp.c"
Settings g_settings;
bool skip_running(void) { return false; }
void rt_log(const char *fmt, ...) {}
const GameInfo *game_info(void) { return NULL; }
int jdsp_open(JdspFill fn, unsigned *format) { return 1; }
void jdsp_cancel(void) {}
void jdsp_start(void) {}

int main(void) {
    wake = CreateEventW(NULL, FALSE, FALSE, NULL);
    done = CreateEventW(NULL, FALSE, FALSE, NULL);
    assert(wake && done);
    audio.active = true;
    audio.gain = 1;
    audio.low = true;
    float dst[2048 * 6];
    unsigned sizes[] = {480, 480, 480, 64, 96, 128, 160, 441, 512, 1024};
    unsigned available[] = {0, 128, 448};
    uint64_t cursor = 0;
    for (unsigned j = 0; j < 1000; j++) {
        unsigned n = sizes[j % 10];
        while (audio.written < cursor + n) {
            uint64_t w = audio.written;
            for (int i = 0; i < 120; i++)
                for (int k = 0; k < 4; k++)
                    audio.samples[(w + i) % CAP][k] = (float)(((w + i) % 16384) + k + 1);
            audio.written += 120;
        }
        g_settings.volume = 0.5f * (j % 3);
        assert(fill(dst, n, 6, cursor) == n);
        for (int i = 0; i < n; i++) {
            const float *p = dst + i * 6;
            assert(!p[2] && !p[3]);
            for (int k = 0; k < 4; k++)
                assert(p[k < 2 ? k : k + 2] == (float)(((cursor + i) % 16384) + k + 1) * g_settings.volume / 32768.f);
        }
        if (j < 3) {
            volatile bool quit = false;
            assert(jdsp_shadow(cursor + available[j], &quit));
        }
        cursor += n;
        assert(audio.read == cursor && audio.delivered == cursor && !audio.gaps);
    }
    audio.active = false;
    assert(!fill(dst, 480, 6, cursor));
    for (int i = 0; i < 480 * 6; i++)
        assert(!dst[i]);
    assert(audio.read == cursor);
    CloseHandle(wake);
    CloseHandle(done);
    puts("PASS: direct fill, partial shadow, gain, channel order, ring wrap, variable requests, disabled output");
}
