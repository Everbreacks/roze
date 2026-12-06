#define _USE_MATH_DEFINES
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ============================================================================
//  ТЕКСТ ПОЗДРАВЛЕНИЯ (открой rose.c в VS Code и напиши свой текст ниже!)
//  Каждая строка в кавычках — отдельная строка на экране.
//  Пустая строка "" делает отступ между абзацами.
// ============================================================================
static const char *GIFT_LINES[] = {
    "тут будет заголовок текста",
    "",
    "Напиши здесь любой текст,",
    "который хочешь подарить.",
    "",
    "Каждая строка появится",
    "плавно справа от розы :)"
};
static const int GIFT_LINES_COUNT = (int)(sizeof(GIFT_LINES) / sizeof(GIFT_LINES[0]));

// ============================================================================
//  ЛЕТЯЩИЙ ТЕКСТ ПРИ ЗАПУСКЕ (похоже на старт ядра Linux, можно заменить!)
// ============================================================================
static const char *BOOT_LOG_LINES[] = {
    "[    0.000000] Linux version 6.12.1-arch1-1 (gcc version 14.2.1)",
    "[    0.000000] Command line: BOOT_IMAGE=/vmlinuz-linux root=/dev/nvme0n1p2 rw quiet",
    "[    0.000000] KERNEL supported cpus: Intel / AMD x86_64",
    "[    0.000000] BIOS-provided physical RAM map:",
    "[    0.000000] BIOS-e820: [mem 0x0000000000000000-0x000000000009ffff] usable",
    "[    0.000000] BIOS-e820: [mem 0x0000000000100000-0x000000007fffffff] usable",
    "[    0.004112] NX (Execute Disable) protection: active",
    "[    0.008204] DMI: GiftEngine Special Edition v1.0, BIOS 12/06/2026",
    "[    0.012931] tsc: Fast TSC calibration using PIT",
    "[    0.018440] e820: update [mem 0x00000000-0x00000fff] usable ==> reserved",
    "[    0.023109] last_pfn = 0x41f000 max_arch_pfn = 0x400000000",
    "[    0.029874] x86/PAT: Configuration [0-7]: WB  WC  UC- UC  WB  WP  UC- WT",
    "[    0.036512] ACPI: Early table checksum verification disabled",
    "[    0.041200] ACPI: RSDP 0x00000000000F05B0 000024 (v02 ALASKA)",
    "[    0.048910] ACPI: XSDT 0x000000007FE10098 0000CC (v01 ALASKA A M I)",
    "[    0.055402] Zone ranges: DMA32 [mem 0x00001000-0xffffffff], Normal [mem 0x100000000-0x41effffff]",
    "[    0.062188] Movable zone start for each node",
    "[    0.069420] Built 1 zonelists, mobility grouping on. Total pages: 4128412",
    "[    0.075103] Policy zone: Normal",
    "[    0.081944] Kernel command line: init=/sbin/init loglevel=7",
    "[    0.088712] Dentry cache hash table entries: 2097152 (order: 12, 16777216 bytes)",
    "[    0.095301] Inode-cache hash table entries: 1048576 (order: 11, 8388608 bytes)",
    "[    0.102419] Memory: 16284120K/16777216K available (18432K kernel code, 3120K rwdata)",
    "[    0.110884] SLUB: HWalign=64, Order=0-3, MinObjects=0, CPUs=16, Nodes=1",
    "[    0.118290] rcu: Preemptible hierarchical RCU implementation.",
    "[    0.125614] NR_IRQS: 524544, nr_irqs: 2152, preallocated irqs: 16",
    "[    0.132009] Console: colour dummy device 80x25",
    "[    0.139411] printk: console [tty0] enabled",
    "[    0.146200] ACPI: Core revision 20240827",
    "[    0.153841] clocksource: hpet: mask: 0xffffffff max_cycles: 0xffffffff",
    "[    0.160992] APIC: Switch to symmetric I/O mode setup",
    "[    0.168400] ..TIMER: vector=0x30 apic1=0 pin1=2 apic2=-1 pin2=-1",
    "[    0.175210] smpboot: CPU0: 13th Gen Core(TM) Processor (family: 0x6, model: 0xba)",
    "[    0.183044] Performance Events: PEBS fmt4+, AnyThread support, 32-deep LBR",
    "[    0.190512] rcu: Hierarchical SRCU implementation.",
    "[    0.198110] smp: Bringing up secondary CPUs ...",
    "[    0.205419] smp: Brought up 1 node, 16 CPUs",
    "[    0.212881] devtmpfs: initialized",
    "[    0.220144] clocksource: jiffies: mask: 0xffffffff max_cycles: 0xffffffff",
    "[    0.228910] NET: Registered PF_NETLINK/PF_ROUTE protocol family",
    "[    0.236402] thermal_sys: Registered thermal governor 'fair_share'",
    "[    0.244019] cpuidle: using governor menu",
    "[    0.251882] PCI: Using configuration type 1 for base access",
    "[    0.259301] ACPI: Added _OSI(Module Device Descriptor)",
    "[    0.267114] ACPI: Added _OSI(Processor Device)",
    "[    0.274890] SCSI subsystem initialized",
    "[    0.282112] usbcore: registered new interface driver usbfs",
    "[    0.289904] usbcore: registered new interface driver hub",
    "[    0.297411] PCI: Probing PCI hardware",
    "[    0.305029] pnp: PnP ACPI init",
    "[    0.312884] clocksource: Switched to clocksource tsc",
    "[    0.320410] VFS: Disk quotas dquot_6.6.0",
    "[    0.328192] NET: Registered PF_INET protocol family",
    "[    0.335804] tcp_listen_portaddr_hash hash table entries: 8192",
    "[    0.343211] UDP hash table entries: 8192 (order: 6, 262144 bytes)",
    "[    0.351009] Unpacking initramfs...",
    "[    0.359412] Freeing initrd memory: 42188K",
    "[    0.367200] workingset: timestamp_bits=40 max_order=22 bucket_order=0",
    "[    0.375018] fuse: init (API version 7.41)",
    "[    0.382914] Block layer SCSI generic (bsg) driver version 0.4 loaded",
    "[    0.390411] io scheduler mq-deadline registered",
    "[    0.398122] nvme nvme0: pci function 0000:01:00.0",
    "[    0.405904] nvme0n1: p1 p2",
    "[    0.413412] EXT4-fs (nvme0n1p2): mounted filesystem with ordered data mode",
    "[    0.421008] systemd[1]: Detected architecture x86-64.",
    "[    0.428910] systemd[1]: Set hostname to <for-kitten>.",
    "[    0.436402] systemd[1]: Queued start job for default target Graphical Interface.",
    "[    0.444192] [  OK  ] Started Journal Service.",
    "[    0.452019] [  OK  ] Mounted Kernel Configuration File System.",
    "[    0.459884] [  OK  ] Reached target Local File Systems.",
    "[    0.467301] [  OK  ] Started Load/Save Random Seed.",
    "[    0.475112] [  OK  ] Reached target System Initialization.",
    "[    0.483004] [  OK  ] Started Daily Cleanup of Temporary Directories.",
    "[    0.490819] [  OK  ] Reached target Basic System.",
    "[    0.498412] [  OK  ] Loading 3D ASCII Rose Geometry...",
    "[    0.506200] [  OK  ] Calibrating crimson-pink petal shaders...",
    "[    0.514009] [  OK  ] Preparing secret message buffer...",
    "[    0.521884] [  OK  ] Target reached: Surprise Ready."
};
static const int BOOT_LOG_COUNT = (int)(sizeof(BOOT_LOG_LINES) / sizeof(BOOT_LOG_LINES[0]));

typedef enum {
    STAGE_BOOT_LOG = 0,
    STAGE_DOTS_3 = 1,
    STAGE_ROSE = 2
} IntroStage;

typedef struct {
    IntroStage stage;
    float timer;
    int log_shown;
} IntroState;

static void intro_init(IntroState *st) {
    st->stage = STAGE_BOOT_LOG;
    st->timer = 0.0f;
    st->log_shown = 1;
}

static void intro_step(IntroState *st, float dt) {
    st->timer += dt;
    if (st->stage == STAGE_BOOT_LOG) {
        if (st->log_shown < BOOT_LOG_COUNT) {
            if (st->timer >= 0.030f) {
                st->timer -= 0.030f;
                st->log_shown += 1;
                if (st->log_shown > BOOT_LOG_COUNT) st->log_shown = BOOT_LOG_COUNT;
            }
        } else if (st->timer >= 0.45f) {
            st->stage = STAGE_DOTS_3;
            st->timer = 0.0f;
        }
    } else if (st->stage == STAGE_DOTS_3) {
        if (st->timer >= 6.5f) {
            st->stage = STAGE_ROSE;
            st->timer = 0.0f;
        }
    }
}

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char ch;
    uint8_t r, g, b;
} Pixel;

typedef struct {
    int width;
    int height;
    float *zbuf;
    Pixel *pixels;
} Canvas;

static inline Vec3 vec3_add(Vec3 a, Vec3 b) {
    return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline Vec3 vec3_sub(Vec3 a, Vec3 b) {
    return (Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline Vec3 vec3_cross(Vec3 a, Vec3 b) {
    return (Vec3){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

static inline float vec3_dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Vec3 vec3_norm(Vec3 v) {
    float len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len < 1e-6f) return (Vec3){0.0f, 1.0f, 0.0f};
    float inv = 1.0f / len;
    return (Vec3){v.x * inv, v.y * inv, v.z * inv};
}

static inline float clampf(float x, float lo, float hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

static inline uint8_t lerpu8(uint8_t a, uint8_t b, float t) {
    t = clampf(t, 0.0f, 1.0f);
    return (uint8_t)(a + (b - a) * t);
}

static Canvas canvas_create(int w, int h) {
    Canvas c;
    c.width = w;
    c.height = h;
    c.zbuf = (float *)malloc((size_t)w * (size_t)h * sizeof(float));
    c.pixels = (Pixel *)malloc((size_t)w * (size_t)h * sizeof(Pixel));
    return c;
}

static void canvas_resize(Canvas *c, int w, int h) {
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    if (c->width == w && c->height == h) return;
    free(c->zbuf);
    free(c->pixels);
    *c = canvas_create(w, h);
}

static void canvas_free(Canvas *c) {
    free(c->zbuf);
    free(c->pixels);
    c->zbuf = NULL;
    c->pixels = NULL;
}

static void canvas_clear(Canvas *c) {
    int n = c->width * c->height;
    for (int i = 0; i < n; i++) {
        c->zbuf[i] = -1e9f;
        c->pixels[i].ch = ' ';
        c->pixels[i].r = 0;
        c->pixels[i].g = 0;
        c->pixels[i].b = 0;
    }
}

typedef struct {
    float cos_y, sin_y;
    float cos_x, sin_x;
    float scale;
    float cam_dist;
    float center_x_frac;
    float center_y_offset;
} RenderParams;

static Vec3 rotate_point(Vec3 p, const RenderParams *rp) {
    // Rotate around Y (spin)
    float x1 = p.x * rp->cos_y + p.z * rp->sin_y;
    float z1 = -p.x * rp->sin_y + p.z * rp->cos_y;
    float y1 = p.y;

    // Tilt forward around X so the top of the rose is nicely visible
    float y2 = y1 * rp->cos_x - z1 * rp->sin_x;
    float z2 = y1 * rp->sin_x + z1 * rp->cos_x;
    return (Vec3){x1, y2, z2};
}

static void plot_point(Canvas *c, Vec3 p, Vec3 normal, int material, float tint,
                       const RenderParams *rp) {
    Vec3 pr = rotate_point(p, rp);
    Vec3 nr = vec3_norm(rotate_point(normal, rp));

    // Double-sided lighting + strong depth shading inside petal folds (like the reference photo)
    Vec3 light_dir = vec3_norm((Vec3){0.35f, 0.35f, 0.92f});
    float ndotl = fabsf(vec3_dot(nr, light_dir));
    float rim = 1.0f - fabsf(nr.z);
    float lum = clampf(0.16f + 0.68f * ndotl + 0.20f * rim * rim, 0.04f, 1.0f);
    if (material == 0) {
        // tint encodes petal height (b) & layer: deep shadow inside folds, bright rim at the top edge
        float depth_ao = 0.14f + 0.95f * powf(clampf(tint, 0.0f, 1.0f), 1.35f);
        lum = clampf(lum * depth_ao, 0.03f, 1.0f);
        if (tint > 0.88f) {
            float edge = (tint - 0.88f) / 0.12f;
            lum = clampf(lum + 0.28f * edge, 0.0f, 1.0f);
        }
    }

    float z_view = rp->cam_dist - pr.z;
    if (z_view < 0.5f) return;

    float inv_z = 1.0f / z_view;
    // Aspect ratio ~0.5 for monospace characters (width ~ 0.5 * height)
    float aspect = 2.0f;
    int sx = (int)floorf(c->width * rp->center_x_frac + pr.x * rp->scale * inv_z * aspect + 0.5f);
    int sy = (int)floorf(c->height * 0.5f - (pr.y - rp->center_y_offset) * rp->scale * inv_z + 0.5f);

    if (sx < 0 || sx >= c->width || sy < 0 || sy >= c->height) return;

    int idx = sy * c->width + sx;
    float depth = -z_view;
    if (depth <= c->zbuf[idx]) return;
    c->zbuf[idx] = depth;

    static const char ramp[] = ".,'`^\":;~-_+<>i!lI?/|*#%&$@";
    int ramp_len = (int)(sizeof(ramp) - 1);
    int ci = (int)(lum * (ramp_len - 1) + 0.5f);
    if (ci < 0) ci = 0;
    if (ci >= ramp_len) ci = ramp_len - 1;

    uint8_t r = 255, g = 0, b = 0;
    if (material == 0) {
        // Vibrant crimson-pink rose palette matching the reference photo
        r = lerpu8(42, 248, lum);
        g = lerpu8(2, 42, lum * lum);
        b = lerpu8(16, 108, lum * 0.92f);
        if (lum > 0.72f) {
            float h = (lum - 0.72f) / 0.28f;
            r = lerpu8(r, 255, h);
            g = lerpu8(g, 118, h);
            b = lerpu8(b, 168, h);
        }
    } else if (material == 1) {
        // Stem & sepals & leaves: dark forest green -> vibrant emerald
        r = lerpu8(10, 65, lum);
        g = lerpu8(48, 195, lum);
        b = lerpu8(16, 75, lum);
        if (tint > 0.5f && lum > 0.7f) {
            g = lerpu8(g, 225, (lum - 0.7f) * 2.0f);
        }
    } else {
        // Thorns: warm dark reddish-brown
        r = lerpu8(70, 160, lum);
        g = lerpu8(25, 70, lum);
        b = lerpu8(25, 55, lum);
    }

    c->pixels[idx].ch = ramp[ci];
    c->pixels[idx].r = r;
    c->pixels[idx].g = g;
    c->pixels[idx].b = b;
}

static Vec3 petal_surface(int petal_idx, int total_petals, float a, float b) {
    float t = (float)petal_idx / (float)(total_petals - 1);
    float golden_angle = 2.39996323f;
    float phi0 = petal_idx * golden_angle;

    // Tight inner spiral -> wide rounded outer petals
    float r_base = 0.015f + 0.34f * powf(t, 0.95f);
    float height = 0.56f + 0.44f * powf(t, 0.72f);
    float tilt = 0.08f + 0.96f * powf(t, 1.08f);

    // Width profile of a single rose petal
    float b_shape = sinf((float)M_PI * powf(clampf(b, 0.0f, 1.0f), 0.64f));
    float angular_span = (0.85f + 0.35f * t) * (1.0f - 0.10f * (1.0f - t));
    float phi = phi0 + a * b_shape * angular_span;

    // Characteristic pointed/folded center of rose petals when viewed from above
    float center_point = (1.0f - a * a) * (0.06f + 0.06f * (1.0f - t)) * powf(b, 1.4f);
    float cup = (1.0f - a * a) * (0.05f + 0.04f * t);
    float curl_t = clampf((b - 0.62f) / 0.38f, 0.0f, 1.0f);
    float curl = curl_t * curl_t * (0.10f + 0.28f * t);

    // Subtle organic wave along outer petal rim
    float wave = 0.025f * t * sinf(a * 4.2f) * b;

    float radial = r_base + b * height * sinf(tilt) + curl + center_point - cup * (1.0f - b * 0.5f) + wave;
    float y = 0.22f * (1.0f - t) + b * height * cosf(tilt) - curl * 0.32f;

    return (Vec3){
        radial * cosf(phi),
        y,
        radial * sinf(phi)
    };
}

static float smoothstep01(float t) {
    t = clampf(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

typedef struct {
    Vec3 pos;
    Vec3 normal;
    float tint;
} RoseVertex;

static RoseVertex *g_rose_mesh = NULL;
static int g_rose_mesh_count = 0;

static void ensure_rose_mesh(void) {
    if (g_rose_mesh) return;
    const int NUM_PETALS = 30;
    const float eps = 0.012f;

    int total = 0;
    for (int p = 0; p < NUM_PETALS; p++) {
        float t = (float)p / (float)(NUM_PETALS - 1);
        int steps_a = 44 + (int)(t * 34);
        int steps_b = 44 + (int)(t * 32);
        total += (steps_a + 1) * (steps_b + 1);
    }

    g_rose_mesh = (RoseVertex *)malloc((size_t)total * sizeof(RoseVertex));
    if (!g_rose_mesh) return;

    int idx = 0;
    for (int p = 0; p < NUM_PETALS; p++) {
        float t = (float)p / (float)(NUM_PETALS - 1);
        int steps_a = 44 + (int)(t * 34);
        int steps_b = 44 + (int)(t * 32);
        float t_pow = powf(t, 0.55f);
        for (int ia = 0; ia <= steps_a; ia++) {
            float a = -1.0f + 2.0f * (float)ia / (float)steps_a;
            float da = (a > 0.97f) ? -eps : eps;
            for (int ib = 0; ib <= steps_b; ib++) {
                float b = (float)ib / (float)steps_b;
                float db = (b > 0.97f) ? -eps : eps;
                Vec3 pos = petal_surface(p, NUM_PETALS, a, b);
                Vec3 pa = petal_surface(p, NUM_PETALS, a + da, b);
                Vec3 pb = petal_surface(p, NUM_PETALS, a, b + db);
                Vec3 va = (da > 0.0f) ? vec3_sub(pa, pos) : vec3_sub(pos, pa);
                Vec3 vb = (db > 0.0f) ? vec3_sub(pb, pos) : vec3_sub(pos, pb);
                Vec3 n = vec3_norm(vec3_cross(va, vb));
                float tint = b * (0.35f + 0.65f * t_pow);
                if (b > 0.90f) tint = clampf(tint + 0.30f * ((b - 0.90f) / 0.10f), 0.0f, 1.0f);
                g_rose_mesh[idx].pos = pos;
                g_rose_mesh[idx].normal = n;
                g_rose_mesh[idx].tint = tint;
                idx++;
            }
        }
    }
    g_rose_mesh_count = idx;
}

static void render_rose(Canvas *c, float angle_y, float slide) {
    ensure_rose_mesh();
    canvas_clear(c);

    float s = smoothstep01(slide);
    float min_dim = (float)(c->width < c->height * 2 ? c->width : c->height * 2);
    RenderParams rp;
    rp.cos_y = cosf(angle_y);
    rp.sin_y = sinf(angle_y);
    // Pure top-down view (90 degrees) looking straight into the rose bud
    float tilt_x = (float)M_PI * 0.5f;
    rp.cos_x = cosf(tilt_x);
    rp.sin_x = sinf(tilt_x);
    rp.cam_dist = 4.2f;
    rp.scale = min_dim * (0.45f - 0.06f * s);
    rp.center_x_frac = 0.50f - 0.24f * s;
    rp.center_y_offset = -0.32f * (1.0f - s);

    for (int i = 0; i < g_rose_mesh_count; i++) {
        const RoseVertex *v = &g_rose_mesh[i];
        plot_point(c, v->pos, v->normal, 0, v->tint, &rp);
    }
}

static void apply_materialize(Canvas *c, float mat, float time_sec) {
    if (mat >= 1.0f) return;
    static const char sparks[] = ".,:;+*#";
    uint32_t frame_tick = (uint32_t)(time_sec * 18.0f);
    int n = c->width * c->height;
    for (int i = 0; i < n; i++) {
        Pixel *px = &c->pixels[i];
        if (px->ch == ' ') continue;

        uint32_t h = (uint32_t)i * 2654435761u;
        h ^= (h >> 16);
        float thresh = (float)(h & 255u) / 255.0f;

        float appear_at = thresh * 0.72f;
        if (mat < appear_at) {
            if (mat > appear_at * 0.35f && ((h + frame_tick * 131u) & 7u) == 0u) {
                px->ch = sparks[(h + frame_tick) % 7u];
                float fade = mat / appear_at;
                px->r = (uint8_t)(px->r * 0.45f * fade);
                px->g = (uint8_t)(px->g * 0.45f * fade);
                px->b = (uint8_t)(px->b * 0.45f * fade);
            } else {
                px->ch = ' ';
            }
        } else {
            float local = clampf((mat - appear_at) / 0.28f, 0.0f, 1.0f);
            if (local < 0.30f) {
                float spark = 1.0f - (local / 0.30f);
                px->r = lerpu8(px->r, 255, spark * 0.65f);
                px->g = lerpu8(px->g, 200, spark * 0.65f);
                px->b = lerpu8(px->b, 225, spark * 0.65f);
            }
            px->r = (uint8_t)(px->r * local);
            px->g = (uint8_t)(px->g * local);
            px->b = (uint8_t)(px->b * local);
        }
    }
}

static void compute_prompt_color(float elapsed_sec, uint8_t *r, uint8_t *g, uint8_t *b) {
    // 1-second smooth fade-in / fade-out cycle; color toggles at each dark minimum
    int cycle = (int)floorf(elapsed_sec);
    float frac = elapsed_sec - (float)cycle;
    float alpha = 0.5f - 0.5f * cosf(2.0f * (float)M_PI * frac);
    // Smooth perceptual curve
    alpha = powf(alpha, 0.85f);

    if ((cycle % 2) == 0) {
        // White
        *r = (uint8_t)(255.0f * alpha);
        *g = (uint8_t)(255.0f * alpha);
        *b = (uint8_t)(255.0f * alpha);
    } else {
        // Red
        *r = (uint8_t)(255.0f * alpha);
        *g = (uint8_t)(35.0f * alpha);
        *b = (uint8_t)(55.0f * alpha);
    }
}

#ifdef _WIN32

#include "font_data.h"

static Canvas g_canvas;
static IntroState g_intro;
static float g_angle = 0.0f;
static float g_elapsed = 0.0f;
static float g_materialize = 0.0f;
static int g_space_pressed = 0;
static float g_slide = 0.0f;
static HANDLE g_font_res = NULL;
static HFONT g_font = NULL;
static HFONT g_prompt_font = NULL;
static HFONT g_gift_font = NULL;
static int g_cell_w = 8;
static int g_cell_h = 16;

static void update_font_and_canvas(HWND hwnd) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    int win_w = rc.right - rc.left;
    int win_h = rc.bottom - rc.top;
    if (win_w < 100) win_w = 100;
    if (win_h < 100) win_h = 100;

    int font_h = win_h / 42;
    if (font_h < 10) font_h = 10;
    if (font_h > 24) font_h = 24;

    if (g_font) DeleteObject(g_font);
    g_font = CreateFontW(
        font_h, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas"
    );

    int prompt_h = (int)(win_h / 13.5f);
    if (prompt_h < 28) prompt_h = 28;
    if (prompt_h > 64) prompt_h = 64;
    if (g_prompt_font) DeleteObject(g_prompt_font);
    g_prompt_font = CreateFontW(
        prompt_h, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SCRIPT, L"Great Vibes"
    );

    int gift_h = win_h / 16;
    if (gift_h < 24) gift_h = 24;
    if (gift_h > 48) gift_h = 48;
    if (g_gift_font) DeleteObject(g_gift_font);
    g_gift_font = CreateFontW(
        gift_h, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SCRIPT, L"Great Vibes"
    );

    HDC hdc = GetDC(hwnd);
    HFONT old = (HFONT)SelectObject(hdc, g_font);
    TEXTMETRICW tm;
    GetTextMetricsW(hdc, &tm);
    g_cell_w = tm.tmAveCharWidth > 0 ? tm.tmAveCharWidth : font_h / 2;
    g_cell_h = tm.tmHeight > 0 ? tm.tmHeight : font_h;
    SelectObject(hdc, old);
    ReleaseDC(hwnd, hdc);

    int cols = win_w / g_cell_w;
    int rows = win_h / g_cell_h;
    canvas_resize(&g_canvas, cols, rows);
}

static void draw_frame(HWND hwnd, HDC hdc) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    int win_w = rc.right - rc.left;
    int win_h = rc.bottom - rc.top;

    HDC mem_dc = CreateCompatibleDC(hdc);
    HBITMAP mem_bmp = CreateCompatibleBitmap(hdc, win_w, win_h);
    HBITMAP old_bmp = (HBITMAP)SelectObject(mem_dc, mem_bmp);

    HBRUSH black_brush = (HBRUSH)GetStockObject(BLACK_BRUSH);
    FillRect(mem_dc, &rc, black_brush);

    HFONT old_font = (HFONT)SelectObject(mem_dc, g_font);
    SetBkMode(mem_dc, TRANSPARENT);

    if (g_intro.stage == STAGE_BOOT_LOG) {
        int line_h = g_cell_h + 2;
        int max_lines = (win_h - 48) / line_h;
        if (max_lines < 1) max_lines = 1;
        int start_idx = g_intro.log_shown - max_lines;
        if (start_idx < 0) start_idx = 0;
        int row = 0;
        for (int i = start_idx; i < g_intro.log_shown; i++) {
            WCHAR wline[512];
            int wlen = MultiByteToWideChar(CP_UTF8, 0, BOOT_LOG_LINES[i], -1, wline, 512);
            if (wlen > 1) {
                int is_ok = (strstr(BOOT_LOG_LINES[i], "[  OK  ]") != NULL);
                SetTextColor(mem_dc, is_ok ? RGB(95, 220, 120) : RGB(195, 200, 205));
                TextOutW(mem_dc, 24, 24 + row * line_h, wline, wlen - 1);
                row++;
            }
        }
    } else if (g_intro.stage == STAGE_DOTS_3) {
        int dots = 1 + (int)floorf(g_intro.timer / 2.0f);
        if (dots > 3) dots = 3;
        WCHAR buf[16] = {0};
        int pos = 0;
        for (int i = 0; i < dots; i++) {
            if (i > 0) buf[pos++] = L' ';
            buf[pos++] = L'.';
        }
        SelectObject(mem_dc, g_prompt_font);
        SetTextColor(mem_dc, RGB(235, 25, 50));
        RECT center_rc = {0, (win_h - 40) / 2, win_w, win_h};
        DrawTextW(mem_dc, buf, pos, &center_rc, DT_CENTER | DT_SINGLELINE | DT_TOP);
    } else {
        int off_x = (win_w - g_canvas.width * g_cell_w) / 2;
        int off_y = (win_h - g_canvas.height * g_cell_h) / 2;

        for (int y = 0; y < g_canvas.height; y++) {
            for (int x = 0; x < g_canvas.width; x++) {
                Pixel px = g_canvas.pixels[y * g_canvas.width + x];
                if (px.ch == ' ') continue;
                WCHAR wch = (WCHAR)px.ch;
                SetTextColor(mem_dc, RGB(px.r, px.g, px.b));
                TextOutW(mem_dc, off_x + x * g_cell_w, off_y + y * g_cell_h, &wch, 1);
            }
        }

        // Draw pulsing prompt at the bottom center (starts after materialization, fades out on Space)
        float s = smoothstep01(g_slide);
        if (g_materialize >= 1.0f && s < 0.35f) {
            float fade = 1.0f - (s / 0.35f);
            uint8_t pr = 255, pg = 255, pb = 255;
            compute_prompt_color(g_elapsed, &pr, &pg, &pb);
            pr = (uint8_t)(pr * fade);
            pg = (uint8_t)(pg * fade);
            pb = (uint8_t)(pb * fade);
            if (pr > 2 || pg > 2 || pb > 2) {
                const WCHAR *prompt = L"нажми на пробел)";
                SelectObject(mem_dc, g_prompt_font);
                SetTextColor(mem_dc, RGB(pr, pg, pb));
                RECT text_rc = {0, (int)(win_h * 0.86f), win_w, win_h};
                DrawTextW(mem_dc, prompt, -1, &text_rc, DT_CENTER | DT_SINGLELINE | DT_TOP);
            }
        }

        // Draw gift text on the right after Space is pressed
        if (s > 0.30f && GIFT_LINES_COUNT > 0) {
            float text_alpha = clampf((s - 0.30f) / 0.70f, 0.0f, 1.0f);
            uint8_t tr = (uint8_t)(255.0f * text_alpha);
            uint8_t tg = (uint8_t)(220.0f * text_alpha);
            uint8_t tb = (uint8_t)(232.0f * text_alpha);

            SelectObject(mem_dc, g_gift_font);
            SetTextColor(mem_dc, RGB(tr, tg, tb));
            TEXTMETRICW gtm;
            GetTextMetricsW(mem_dc, &gtm);
            int line_h = (int)(gtm.tmHeight * 1.35f);
            int total_h = GIFT_LINES_COUNT * line_h;
            int start_y = (win_h - total_h) / 2;
            int start_x = (int)(win_w * 0.54f);

            for (int i = 0; i < GIFT_LINES_COUNT; i++) {
                WCHAR wline[512];
                int wlen = MultiByteToWideChar(CP_UTF8, 0, GIFT_LINES[i], -1, wline, 512);
                if (wlen > 1) {
                    RECT lrc = {start_x, start_y + i * line_h, win_w - 32, start_y + (i + 1) * line_h};
                    DrawTextW(mem_dc, wline, -1, &lrc, DT_LEFT | DT_SINGLELINE | DT_TOP);
                }
            }
        }
    }

    BitBlt(hdc, 0, 0, win_w, win_h, mem_dc, 0, 0, SRCCOPY);

    SelectObject(mem_dc, old_font);
    SelectObject(mem_dc, old_bmp);
    DeleteObject(mem_bmp);
    DeleteDC(mem_dc);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        DWORD num_fonts = 0;
        g_font_res = AddFontMemResourceEx((PVOID)g_script_font_data, g_script_font_size, NULL, &num_fonts);
        intro_init(&g_intro);
        ensure_rose_mesh();
        g_canvas = canvas_create(80, 40);
        update_font_and_canvas(hwnd);
        render_rose(&g_canvas, g_angle, g_slide);
        SetTimer(hwnd, 1, 16, NULL);
        return 0;
    }
    case WM_SIZE:
        update_font_and_canvas(hwnd);
        if (g_intro.stage == STAGE_ROSE) {
            render_rose(&g_canvas, g_angle, g_slide);
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_TIMER:
        if (g_intro.stage != STAGE_ROSE) {
            intro_step(&g_intro, 0.016f);
            if (g_intro.stage == STAGE_ROSE) {
                render_rose(&g_canvas, g_angle, g_slide);
                apply_materialize(&g_canvas, g_materialize, g_angle);
            }
        } else {
            g_angle += 0.015f;
            if (g_angle > 2.0f * (float)M_PI) g_angle -= 2.0f * (float)M_PI;
            if (g_materialize < 1.0f) {
                g_materialize += 0.008f; // ~2 seconds at 60 FPS
                if (g_materialize > 1.0f) g_materialize = 1.0f;
            } else {
                g_elapsed += 0.016f;
            }
            if (g_space_pressed && g_slide < 1.0f) {
                g_slide += 0.014f;
                if (g_slide > 1.0f) g_slide = 1.0f;
            }
            render_rose(&g_canvas, g_angle, g_slide);
            apply_materialize(&g_canvas, g_materialize, g_angle);
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        draw_frame(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_KEYDOWN:
        if (wParam == VK_SPACE && g_intro.stage == STAGE_ROSE) {
            g_space_pressed = 1;
        } else if (wParam == VK_ESCAPE) {
            DestroyWindow(hwnd);
        }
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        if (g_font) DeleteObject(g_font);
        if (g_prompt_font) DeleteObject(g_prompt_font);
        if (g_gift_font) DeleteObject(g_gift_font);
        if (g_font_res) RemoveFontMemResourceEx(g_font_res);
        canvas_free(&g_canvas);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)pCmdLine;
    (void)nCmdShow;

    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"RoseGiftWindowClass";
    RegisterClassExW(&wc);

    int screen_w = GetSystemMetrics(SM_CXSCREEN);
    int screen_h = GetSystemMetrics(SM_CYSCREEN);
    // Roughly half the screen, centered
    int win_w = (int)(screen_w * 0.56f);
    int win_h = (int)(screen_h * 0.78f);
    int pos_x = (screen_w - win_w) / 2;
    int pos_y = (screen_h - win_h) / 2;

    HWND hwnd = CreateWindowExW(
        0,
        wc.lpszClassName,
        L"тут будет заголовок",
        WS_OVERLAPPEDWINDOW,
        pos_x, pos_y, win_w, win_h,
        NULL, NULL, hInstance, NULL
    );
    if (!hwnd) return 1;

    ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}

#else

#include <fcntl.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static volatile sig_atomic_t g_running = 1;

static void handle_sigint(int sig) {
    (void)sig;
    g_running = 0;
}

static void get_term_size(int *cols, int *rows) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 && ws.ws_row > 0) {
        *cols = ws.ws_col;
        *rows = ws.ws_row;
    } else {
        *cols = 90;
        *rows = 42;
    }
}

static int utf8_strlen(const char *str) {
    int count = 0;
    while (*str) {
        if (((unsigned char)*str & 0xC0) != 0x80) count++;
        str++;
    }
    return count;
}

static void print_terminal_frame(const Canvas *c, float elapsed_sec, float slide, int show_prompt) {
    float s = smoothstep01(slide);

    const char *prompt = "нажми на пробел)";
    const int prompt_chars = 16;
    int prompt_row = c->height - 4;
    if (prompt_row < 0) prompt_row = c->height - 1;
    int prompt_col = (c->width - prompt_chars) / 2;
    if (prompt_col < 0) prompt_col = 0;

    uint8_t pr = 255, pg = 255, pb = 255;
    if (show_prompt && s < 0.35f) {
        float fade = 1.0f - (s / 0.35f);
        compute_prompt_color(elapsed_sec, &pr, &pg, &pb);
        pr = (uint8_t)(pr * fade);
        pg = (uint8_t)(pg * fade);
        pb = (uint8_t)(pb * fade);
    } else {
        pr = pg = pb = 0;
    }

    // Gift text layout on the right
    int show_gift = (s > 0.30f && GIFT_LINES_COUNT > 0);
    float text_alpha = show_gift ? clampf((s - 0.30f) / 0.70f, 0.0f, 1.0f) : 0.0f;
    uint8_t tr = (uint8_t)(255.0f * text_alpha);
    uint8_t tg = (uint8_t)(220.0f * text_alpha);
    uint8_t tb = (uint8_t)(232.0f * text_alpha);
    int gift_col = (int)(c->width * 0.54f);
    int gift_step_y = (c->height >= 36) ? 2 : 1;
    int gift_total_rows = GIFT_LINES_COUNT * gift_step_y;
    int gift_start_row = (c->height - gift_total_rows) / 2;
    if (gift_start_row < 1) gift_start_row = 1;

    int prev_r = -1, prev_g = -1, prev_b = -1;
    for (int y = 0; y < c->height; y++) {
        if (show_prompt && s < 0.35f && y == prompt_row && c->width >= prompt_chars && (pr > 2 || pg > 2 || pb > 2)) {
            if (prev_r != -1) {
                fputs("\x1b[0m", stdout);
                prev_r = prev_g = prev_b = -1;
            }
            for (int i = 0; i < prompt_col; i++) putchar(' ');
            printf("\x1b[1;38;2;%u;%u;%um%s\x1b[0m", pr, pg, pb, prompt);
            int rem = c->width - prompt_col - prompt_chars;
            for (int i = 0; i < rem; i++) putchar(' ');
            if (y + 1 < c->height) putchar('\n');
            continue;
        }

        const char *line_text = NULL;
        int line_chars = 0;
        if (show_gift && y >= gift_start_row && (y - gift_start_row) % gift_step_y == 0) {
            int li = (y - gift_start_row) / gift_step_y;
            if (li >= 0 && li < GIFT_LINES_COUNT && GIFT_LINES[li][0] != '\0') {
                line_text = GIFT_LINES[li];
                line_chars = utf8_strlen(line_text);
            }
        }

        for (int x = 0; x < c->width; x++) {
            if (line_text && x == gift_col && x + line_chars <= c->width) {
                if (prev_r != -1) {
                    fputs("\x1b[0m", stdout);
                    prev_r = prev_g = prev_b = -1;
                }
                printf("\x1b[1;38;2;%u;%u;%um%s\x1b[0m", tr, tg, tb, line_text);
                x += line_chars - 1;
                continue;
            }

            Pixel px = c->pixels[y * c->width + x];
            if (px.ch == ' ') {
                if (prev_r != -1) {
                    fputs("\x1b[0m", stdout);
                    prev_r = prev_g = prev_b = -1;
                }
                putchar(' ');
            } else {
                if (px.r != prev_r || px.g != prev_g || px.b != prev_b) {
                    printf("\x1b[38;2;%u;%u;%um", px.r, px.g, px.b);
                    prev_r = px.r;
                    prev_g = px.g;
                    prev_b = px.b;
                }
                putchar(px.ch);
            }
        }
        if (prev_r != -1) {
            fputs("\x1b[0m", stdout);
            prev_r = prev_g = prev_b = -1;
        }
        if (y + 1 < c->height) {
            putchar('\n');
        }
    }
}

static void print_intro_terminal(const IntroState *st, int cols, int rows) {
    if (st->stage == STAGE_BOOT_LOG) {
        int max_lines = rows - 2;
        if (max_lines < 1) max_lines = 1;
        int start_idx = st->log_shown - max_lines;
        if (start_idx < 0) start_idx = 0;
        for (int i = start_idx; i < st->log_shown; i++) {
            const char *line = BOOT_LOG_LINES[i];
            int is_ok = (strstr(line, "[  OK  ]") != NULL);
            if (is_ok) {
                fputs(" \x1b[38;2;95;220;120m", stdout);
            } else {
                fputs(" \x1b[38;2;195;200;205m", stdout);
            }
            int max_chars = cols - 2;
            if (max_chars > 0) {
                printf("%.*s", max_chars, line);
            }
            fputs("\x1b[0m\x1b[K\n", stdout);
        }
    } else if (st->stage == STAGE_DOTS_3) {
        int dots = 1 + (int)floorf(st->timer / 2.0f);
        if (dots > 3) dots = 3;
        int target_row = rows / 2;
        for (int r = 0; r < target_row; r++) putchar('\n');
        int pad = (cols - (dots * 2 - 1)) / 2;
        if (pad < 0) pad = 0;
        for (int i = 0; i < pad; i++) putchar(' ');
        fputs("\x1b[1;38;2;235;25;50m", stdout);
        for (int i = 0; i < dots; i++) {
            if (i > 0) putchar(' ');
            putchar('.');
        }
        fputs("\x1b[0m\x1b[K", stdout);
    }
}

int main(int argc, char **argv) {
    int once = (argc > 1 && strcmp(argv[1], "--once") == 0);
    if (once) {
        float test_slide = (argc > 2 && strcmp(argv[2], "--gift") == 0) ? 1.0f : 0.0f;
        Canvas c = canvas_create(110, 44);
        render_rose(&c, 0.5f, test_slide);
        print_terminal_frame(&c, 0.5f, test_slide, 1);
        putchar('\n');
        canvas_free(&c);
        return 0;
    }

    static char outbuf[1048576];
    setvbuf(stdout, outbuf, _IOFBF, sizeof(outbuf));
    signal(SIGINT, handle_sigint);
    signal(SIGTERM, handle_sigint);

    struct termios orig_term;
    int has_tty = isatty(STDIN_FILENO);
    int orig_flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    if (has_tty) {
        tcgetattr(STDIN_FILENO, &orig_term);
        struct termios raw = orig_term;
        raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        if (orig_flags != -1) fcntl(STDIN_FILENO, F_SETFL, orig_flags | O_NONBLOCK);
    }

    int cols = 0, rows = 0;
    get_term_size(&cols, &rows);
    Canvas c = canvas_create(cols, rows);

    IntroState intro;
    intro_init(&intro);
    ensure_rose_mesh();

    fputs("\x1b[2J\x1b[?25l", stdout);
    float angle = 0.0f;
    float elapsed = 0.0f;
    float materialize = 0.0f;
    int space_pressed = 0;
    float slide = 0.0f;

    const double target_frame = 1.0 / 60.0;
    double prev_t = now_sec();

    while (g_running) {
        double frame_start = now_sec();
        float dt = (float)(frame_start - prev_t);
        if (dt > 0.1f) dt = 0.1f;
        if (dt < 0.001f) dt = 0.016f;
        prev_t = frame_start;

        char ch;
        while (read(STDIN_FILENO, &ch, 1) > 0) {
            if (ch == ' ' && intro.stage == STAGE_ROSE) {
                space_pressed = 1;
            } else if (ch == 'q' || ch == 'Q' || ch == 27) {
                g_running = 0;
            }
        }

        int new_cols = 0, new_rows = 0;
        get_term_size(&new_cols, &new_rows);
        if (new_cols != cols || new_rows != rows) {
            cols = new_cols;
            rows = new_rows;
            canvas_resize(&c, cols, rows);
            fputs("\x1b[2J", stdout);
        }

        fputs("\x1b[?2026h\x1b[H", stdout);
        if (intro.stage != STAGE_ROSE) {
            IntroStage prev_stage = intro.stage;
            intro_step(&intro, dt);
            if (intro.stage != prev_stage) {
                fputs("\x1b[2J\x1b[H", stdout);
            }
            if (intro.stage != STAGE_ROSE) {
                print_intro_terminal(&intro, cols, rows);
            } else {
                render_rose(&c, angle, slide);
                apply_materialize(&c, materialize, angle);
                print_terminal_frame(&c, elapsed, slide, materialize >= 1.0f);
            }
        } else {
            if (materialize < 1.0f) {
                materialize += 0.50f * dt; // 2 seconds
                if (materialize > 1.0f) materialize = 1.0f;
            } else {
                elapsed += dt;
            }
            if (space_pressed && slide < 1.0f) {
                slide += 0.85f * dt;
                if (slide > 1.0f) slide = 1.0f;
            }
            render_rose(&c, angle, slide);
            apply_materialize(&c, materialize, angle);
            print_terminal_frame(&c, elapsed, slide, materialize >= 1.0f);
            angle += 0.90f * dt;
            if (angle > 2.0f * (float)M_PI) angle -= 2.0f * (float)M_PI;
        }
        fputs("\x1b[?2026l", stdout);
        fflush(stdout);

        double frame_used = now_sec() - frame_start;
        double sleep_sec = target_frame - frame_used;
        if (sleep_sec > 0.0005) {
            usleep((useconds_t)(sleep_sec * 1e6));
        }
    }

    if (has_tty) {
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_term);
        if (orig_flags != -1) fcntl(STDIN_FILENO, F_SETFL, orig_flags);
    }

    fputs("\x1b[0m\x1b[?25h\x1b[2J\x1b[H", stdout);
    fflush(stdout);
    canvas_free(&c);
    free(g_rose_mesh);
    g_rose_mesh = NULL;
    return 0;
}

#endif
