#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

enum { W = 60, H = 22, MAXB = 220, NI = 8, NH = 6, NO = 4, HIST = 600 };
enum { EMPTY, FOOD, WALL };

typedef struct {
    uint32_t id;
    int16_t x, y, energy, age, gen;
    uint8_t dir, hue;
    int8_t a[NH][NI], b[NO][NH];            /* the brain: 72 bytes of DNA */
} Bug;

typedef struct {
    uint64_t rng;
    uint32_t tick, births, deaths, ids;
    int n, mut, best;
    uint8_t map[H][W];
    int16_t occ[H][W];                      /* bug index + 1, O(1) lookups */
    Bug bug[MAXB];
} World;

static World w, hist[HIST];
static int head, saved, cx = W / 2, cy = H / 2, popg[26];
static uint32_t sel;
static volatile sig_atomic_t quit;
static const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};

static uint32_t rnd(uint32_t m) {
    w.rng ^= w.rng << 13; w.rng ^= w.rng >> 7; w.rng ^= w.rng << 17;
    return (uint32_t)(w.rng % m);
}
static int clamp(int v) { return v > 127 ? 127 : v < -127 ? -127 : v; }

static void spawn(int x, int y) {
    if (w.n >= MAXB || w.map[y][x] == WALL || w.occ[y][x]) return;
    Bug *c = &w.bug[w.n];
    memset(c, 0, sizeof *c);
    c->id = ++w.ids; c->x = x; c->y = y; c->energy = 140;
    c->dir = rnd(4); c->hue = rnd(256);
    for (int i = 0; i < NH * NI; i++) (&c->a[0][0])[i] = (int)rnd(255) - 127;
    for (int i = 0; i < NO * NH; i++) (&c->b[0][0])[i] = (int)rnd(255) - 127;
    w.occ[y][x] = ++w.n;
}

static int smell(int x, int y, int d) {
    int s = 0;
    for (int k = 1; k <= 5; k++) {
        int px = (x + DX[d] * k + W) % W, py = (y + DY[d] * k + H) % H;
        if (w.map[py][px] == WALL) break;
        if (w.map[py][px] == FOOD) s += (6 - k) * 25;
    }
    return clamp(s);
}

static void think(const Bug *c, int *in, int *h, int *o) {
    int px = (c->x + DX[c->dir] + W) % W, py = (c->y + DY[c->dir] + H) % H;
    int other = w.occ[py][px];
    int kin = other && abs(w.bug[other - 1].hue - c->hue) < 16;
    in[0] = smell(c->x, c->y, c->dir);
    in[1] = smell(c->x, c->y, (c->dir + 3) & 3);
    in[2] = smell(c->x, c->y, (c->dir + 1) & 3);
    in[3] = w.map[py][px] == WALL ? 127 : 0;
    in[4] = other && !kin ? 127 : 0;
    in[5] = kin ? 127 : 0;
    in[6] = clamp(c->energy / 2);
    in[7] = 127;
    for (int j = 0; j < NH; j++) {
        int s = 0;
        for (int i = 0; i < NI; i++) s += c->a[j][i] * in[i];
        h[j] = clamp(s / 64);
    }
    for (int k = 0; k < NO; k++) {
        int s = 0;
        for (int j = 0; j < NH; j++) s += c->b[k][j] * h[j];
        o[k] = clamp(s / 64);
    }
}

static void reindex(void) {
    int n = 0;
    for (int i = 0; i < w.n; i++) {
        if (w.bug[i].energy > 0 && w.bug[i].age < 900) w.bug[n++] = w.bug[i];
        else w.deaths++;
    }
    w.n = n;
    memset(w.occ, 0, sizeof w.occ);
    for (int i = 0; i < n; i++) w.occ[w.bug[i].y][w.bug[i].x] = i + 1;
}

static void step(void) {
    int n = w.n;
    for (int i = 0; i < n; i++) {
        Bug *c = &w.bug[i];
        if (c->energy <= 0) continue;
        int in[NI], h[NH], o[NO];
        think(c, in, h, o);
        c->age++; c->energy--;
        if (o[0] > 20 && o[0] > o[1]) c->dir = (c->dir + 3) & 3;
        else if (o[1] > 20) c->dir = (c->dir + 1) & 3;
        int px = (c->x + DX[c->dir] + W) % W, py = (c->y + DY[c->dir] + H) % H;
        int other = w.occ[py][px];
        if (other && o[3] > 40) {                       /* bite */
            Bug *v = &w.bug[other - 1];
            int take = v->energy < 40 ? v->energy : 40;
            if (take > 0) { v->energy -= take; c->energy += take * 3 / 4; }
        } else if (!other && o[2] > 0 && w.map[py][px] != WALL) {
            w.occ[c->y][c->x] = 0;
            c->x = px; c->y = py;
            w.occ[py][px] = i + 1;
            if (w.map[py][px] == FOOD) { w.map[py][px] = EMPTY; c->energy += 45; }
        }
        if (c->energy > 220 && w.n < MAXB) {            /* breed */
            int bx = (c->x - DX[c->dir] + W) % W, by = (c->y - DY[c->dir] + H) % H;
            if (!w.occ[by][bx] && w.map[by][bx] != WALL) {
                Bug *k = &w.bug[w.n];
                c->energy /= 2;
                *k = *c;
                k->id = ++w.ids; k->x = bx; k->y = by; k->age = 0; k->gen++;
                k->hue += (int)rnd(9) - 4;
                int8_t *g = &k->a[0][0], *q = &k->b[0][0];
                for (int j = 0; j < NH * NI; j++) if ((int)rnd(100) < w.mut) g[j] = clamp(g[j] + (int)rnd(65) - 32);
                for (int j = 0; j < NO * NH; j++) if ((int)rnd(100) < w.mut) q[j] = clamp(q[j] + (int)rnd(65) - 32);
                if (k->gen > w.best) w.best = k->gen;
                w.occ[by][bx] = ++w.n;
                w.births++;
            }
        }
    }
    reindex();
    for (int i = 0; i < 5; i++) {                       /* regrowth + drifting oasis */
        int x = rnd(W), y = rnd(H);
        if (i > 2) { x = (w.tick / 40 + rnd(12)) % W; y = H / 3 + rnd(8); }
        if (w.map[y][x] == EMPTY) w.map[y][x] = FOOD;
    }
    if (w.n < 14) spawn(rnd(W), rnd(H));                /* immigrants */
    w.tick++;
}

static void genesis(void) {
    memset(&w, 0, sizeof w);
    w.rng = (uint64_t)time(NULL) | 1;
    w.mut = 6;
    for (int i = 0; i < 350; i++) w.map[rnd(H)][rnd(W)] = FOOD;
    for (int i = 0; i < 90; i++) spawn(rnd(W), rnd(H));
}

static void paint(int r, int what) {                    /* 1 = feast, 0 = meteor */
    for (int y = -r; y <= r; y++)
        for (int x = -r * 2; x <= r * 2; x++) {
            int px = (cx + x + W) % W, py = (cy + y + H) % H;
            if (what) { if (w.map[py][px] == EMPTY) w.map[py][px] = FOOD; }
            else {
                w.map[py][px] = EMPTY;
                if (w.occ[py][px]) w.bug[w.occ[py][px] - 1].energy = 0;
            }
        }
    reindex();
}

static const char *disk(int save) {
    static World t;
    FILE *f = fopen("petri.sav", save ? "wb" : "rb");
    if (!f) return "cannot open petri.sav";
    int ok = save ? fwrite(&w, sizeof w, 1, f) == 1 : fread(&t, sizeof t, 1, f) == 1;
    fclose(f);
    if (!ok) return "save file error";
    if (!save) { w = t; saved = 0; }
    return save ? "universe saved" : "universe loaded";
}

static char out[1 << 17];
static size_t len;
static void P(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(out + len, sizeof out - len, fmt, ap);
    va_end(ap);
    if (n > 0 && len + n < sizeof out) len += n;
}
static void rgb(int hue) {
    int s = hue * 6 / 256, f = (hue * 6 % 256) * 175 / 255;
    int u = 80 + f, d = 255 - f;
    int c[6][3] = {{255,u,80},{d,255,80},{80,255,u},{80,d,255},{u,80,255},{255,80,d}};
    P("\033[38;2;%d;%d;%dm", c[s][0], c[s][1], c[s][2]);
}
static void bar(const char *name, int v) {
    int n = abs(v) * 10 / 127;
    P("%-8s\033[%dm", name, v < 0 ? 31 : 32);
    for (int i = 0; i < 10; i++) P(i < n ? "█" : "░");
    P("\033[0m");
}

static void panel(int row, const Bug *s, const int *in, const int *o, int mood) {
    static const char *iname[] = {"food ^","food <","food >","wall","stranger","kin","energy"};
    static const char *oname[] = {"turn <","turn >","walk","BITE"};
    static const char *tick[] = {"▁","▂","▃","▄","▅","▆","▇","█"};
    P("  ");
    if (row == 0) P("tick %-7u %s", w.tick, mood ? "|| PAUSED" : ">> LIVE");
    else if (row == 1) P("alive %-4d max gen %d", w.n, w.best);
    else if (row == 2) P("born %-6u died %u", w.births, w.deaths);
    else if (row == 3) P("mutation %d%%  rewind %d", w.mut, saved);
    else if (row == 4) for (int i = 0; i < 26; i++) P("%s", tick[popg[i] * 7 / MAXB]);
    else if (!s) { if (row == 6) P("press c to inspect a mind"); }
    else if (row == 6) { rgb(s->hue); P("MIND #%u\033[0m gen %d", s->id, s->gen); }
    else if (row == 7) P("energy %d  age %d", s->energy, s->age);
    else if (row >= 9 && row < 16) bar(iname[row - 9], in[row - 9]);
    else if (row == 16) P("   ... %d hidden neurons", NH);
    else if (row >= 17 && row < 21) bar(oname[row - 17], o[row - 17]);
}

static void draw(int paused, const char *msg) {
    const Bug *s = NULL;
    for (int i = 0; i < w.n; i++) if (w.bug[i].id == sel) s = &w.bug[i];
    int in[NI] = {0}, h[NH], o[NO] = {0};
    if (s) think(s, in, h, o);
    len = 0;
    P("\033[H\033[1;36m PETRI \033[0m a pocket universe with a time machine\033[K\n+");
    for (int x = 0; x < W; x++) P("-");
    P("+\033[K\n");
    for (int y = 0; y < H; y++) {
        P("|");
        for (int x = 0; x < W; x++) {
            int i = w.occ[y][x];
            if (x == cx && y == cy) P("\033[7m");
            if (i) {
                const Bug *c = &w.bug[i - 1];
                if (c == s) P("\033[48;2;255;255;255m");
                rgb(c->hue);
                P("%c", "^>v<"[c->dir]);
            } else if (w.map[y][x] == FOOD) P("\033[38;2;70;130;70m·");
            else P(w.map[y][x] == WALL ? "\033[37m#" : " ");
            P("\033[0m");
        }
        P("|"); panel(y, s, in, o, paused); P("\033[K\n");
    }
    P("+");
    for (int x = 0; x < W; x++) P("-");
    P("+\033[K\n wasd move  f feast  b wall  m meteor  n newborn  c inspect  space pause\033[K\n"
      " z REWIND  +/- speed  [ ] mutation  o save  l load  r reset  q quit\033[K\n"
      " \033[33m%s\033[0m\033[K\033[J", msg);
    fwrite(out, 1, len, stdout);
    fflush(stdout);
}

#ifndef _WIN32
static struct termios old;
#endif
static void restore(void) {
    printf("\033[0m\033[?25h\033[?1049l");
#ifndef _WIN32
    tcsetattr(0, TCSANOW, &old);
#endif
}
static void setup(void) {
#ifdef _WIN32
#else
    tcgetattr(0, &old);
    struct termios t = old;
    t.c_lflag &= ~(ICANON | ECHO);
    t.c_cc[VMIN] = 0; t.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &t);
#endif
    atexit(restore);
    printf("\033[?1049h\033[?25l\033[2J");
}
static int key(void) {
#ifdef _WIN32
    return _kbhit() ? _getch() : -1;
#else
    unsigned char c;
    return read(0, &c, 1) == 1 ? c : -1;
#endif
}
static void nap(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}
static void stop(int s) { (void)s; quit = 1; }

int main(int argc, char **argv) {
    genesis();
    if (argc > 1 && !strcmp(argv[1], "--bench")) {
        clock_t t = clock();
        for (int i = 0; i < 100000; i++) step();
        printf("100000 ticks in %.2fs | alive %d | max gen %d | births %u\n",
               (double)(clock() - t) / CLOCKS_PER_SEC, w.n, w.best, w.births);
        return 0;
    }
    setup();
    signal(SIGINT, stop);
    int paused = 0, speed = 3, frame = 0, k;
    const char *msg = "Let it run a few minutes: watch them learn to hunt food.";
    const int delay[] = {250, 150, 90, 50, 25, 8, 0};
    while (!quit) {
        while ((k = key()) != -1) {
            switch (k) {
            case 'q': quit = 1; break;
            case ' ': paused = !paused; break;
            case 'w': cy = (cy + H - 1) % H; break;
            case 's': cy = (cy + 1) % H; break;
            case 'a': cx = (cx + W - 1) % W; break;
            case 'd': cx = (cx + 1) % W; break;
            case 'f': paint(2, 1); msg = "A feast falls from the sky."; break;
            case 'm': paint(3, 0); msg = "METEOR! Press z to undo history."; break;
            case 'n': spawn(cx, cy); break;
            case 'b':
                if (!w.occ[cy][cx]) w.map[cy][cx] = w.map[cy][cx] == WALL ? EMPTY : WALL;
                break;
            case 'c':
                if (w.occ[cy][cx]) sel = w.bug[w.occ[cy][cx] - 1].id;
                else if (w.n) {                         /* else follow the most evolved */
                    int best = 0;
                    for (int i = 1; i < w.n; i++) if (w.bug[i].gen > w.bug[best].gen) best = i;
                    sel = w.bug[best].id;
                }
                break;
            case 'z':
                if (saved) {
                    head = (head + HIST - 1) % HIST; w = hist[head]; saved--;
                    paused = 1; msg = "Time rewound. Change something, then press space.";
                } else msg = "No earlier history.";
                break;
            case '+': case '=': if (speed < 6) speed++; break;
            case '-': if (speed > 0) speed--; break;
            case ']': if (w.mut < 50) w.mut++; break;
            case '[': if (w.mut > 0) w.mut--; break;
            case 'o': msg = disk(1); break;
            case 'l': msg = disk(0); break;
            case 'r': genesis(); saved = 0; msg = "A new universe."; break;
            }
        }
        if (!paused) {
            if (w.tick % 10 == 0) {
                hist[head] = w; head = (head + 1) % HIST;
                if (saved < HIST) saved++;
            }
            step();
            if (w.tick % 20 == 0) {
                memmove(popg, popg + 1, 25 * sizeof *popg);
                popg[25] = w.n;
            }
        }
        if (paused || speed < 6 || ++frame % 8 == 0) draw(paused, msg);
        nap(paused ? 40 : delay[speed]);
    }
    return 0;
}
