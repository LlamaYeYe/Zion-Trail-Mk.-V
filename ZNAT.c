/*
 * ZNAT: the screen blit of the compiled-C builds of Zion Trail (Pip-Boy 3000 Mk V and 3000a: both an STM32F407VE, Cortex-M4 at 168 MHz).
 * It does what Pip.blitImage (Mk V) and the OS's h.flip (3000a) do: it sends the game's picture to the LCD, but through a colour table of its own.
 *
 * Built to a raw position-independent Cortex-M4 binary (ZNAT.BIN) the way PipStream builds PIPDEC.BIN, and run with
 *   E.nativeCall(1, 'int(int,int,int)', fs.readFileSync('.../ZNAT.BIN'))
 * One entry point, first in .text, no globals, no libc, no tables in .rodata. Build: ./build.sh (clang, llvm-objcopy). -DHOST: LCD writes become host_cmd / host_dat calls.
 *
 *   int zn(int op, int tbl, int unused)     tbl: the address of an int32 P[16] (E.getAddressOf(Int32Array(16), true))
 *   op 0  returns 0x5A4E4154 ("ZNAT"): the call works
 *   op 1  a picture of 2 or 4 bits a pixel to the LCD:
 *         P[0] the first byte, P[1] w (a multiple of 8 / bpp), P[2] h, P[3] x, P[4] y on the LCD, P[5] bytes from one row of the picture to the next,
 *         P[6] bits a pixel (2 or 4), P[7] the colour table: u16 RGB565, 2 rows of (P[10] + 1, or 1 << bpp) colours for each band of P[8] picture rows (the even row, the odd row of the LCD),
 *         P[9] 0: the first pixel of a byte is in the high bits (msb), 1: in the low bits, P[10] the colours used less one (3: only the lowest two bits of a pixel count, so a table of 4 colours
 *         does for a 4 bit picture; 0: all of them).  Returns the cycles it took, or -1 if the call is wrong.
 *   op 3  (only when built with -DCELL) a number (an FNV hash, as an int; -1 if the table is wrong) of the picture and of the table of op 2: it is the same while neither changed
 *   op 2  (only when built with -DCELL: the Cell build; returns 1, or -1 if the table is wrong) the whole LCD, 480 x 320 (outside the picture in the colour of level 0 of the table of op 1, the game's background, so no stripe of another colour is left at the edges), with the picture of op 1
 *         (2 or 4 bits a pixel, only the lowest two bits of a pixel count) inside it, and a colour set for each place of the picture instead of one table:
 *         the places are small cells of a scene and the opaque parts of sprites; the rest of the picture (the text, the frames) uses the table of op 1 (P[7]: 2 rows of 4 colours). Everything is relative to the
 *         address of P (the firmware moves buffers), which is 2768 bytes long:
 *         P[11] the number of sprites (at most 12), P[12] P[13] the scene's x and y on the picture (the game's own pixels), P[14] its height (0: no scene), P[15] the bytes of the whole table (2768), P[8] the number of holes (0 to 4)
 *         byte 80:  the scene's 32 colour sets (4 u16 RGB565 each, one for each level), ids 1 to 32; the odd rows of the screen are 25/32 of the even colours
 *         byte 336: the scene's cells, 10 bytes a row of 16 rows (34 px each), each the number (0 to 31) of its colour set
 *                   (a scene 94 rows high is a talking head: its cells are 4 across of 22 px, 8 rows high, so 4 bytes a row of 8 rows)
 *         byte 476: the sprites, 12 bytes each: x, y (int16), height, width (uint16), the place of its record in the pool (uint16, bytes from byte 652), the length of the record (uint16); the first one drawn is the first
 *         byte 620: the holes, P[8] of them (at most 4), 8 bytes each: x0, y0, x1, y1 (int16, both ends inside): a part of the picture that is drawn over the scene and the sprites
 *                   (a box with text on it) and so has no colour of the picture's own: it uses the table of op 1 (P[7])
 *         byte 652: the pool of the sprites' records (2116 bytes, as many as fit, each as long as it needs): [255][n: the number of colour sets, 1 to 10][the length of the record, u16 (the game reads it; this code takes the length from the sprite)][n x 4 u16: the colours of the levels of each set]
 *                   [the cells: a map of 8 x 8 pixel cells, (width + 7) / 8 across, (height + 7) / 8 down, a nibble each (the low nibble of a byte first): 0 = the scene shows through there, 1 to n = that colour set]
 *                   [the outline: for each row of the sprite x0 and x1: only the pixels from x0 up to (not with) x1 of that row belong to the sprite, the others show the scene (the width is 255 at most). A byte a row: the step
 *                   of x0 and of x1 from the row above (both start at 0), each plus 7 in a nibble (x0 in the high one), or the byte 255 and the two bytes x0 and x1 themselves]
 *         a later sprite is over an earlier one, the sprites over the scene, the holes over all of them.
 *   The LCD is written the way PipStream does it (FSMC: command 0x60000000, data 0x60020000: a window 0x2A, 0x2B, then 0x2C and the pixels).
 *
 * Credit: the way the native code is loaded and called follows PipStream (https://github.com/AidansLab/PipStreamApp) by Aidan Lee-Calamera (@AidansLab, https://github.com/AidansLab).
 * Writing straight to the LCD this way is his method too (PipStream, PIPDEC.c; Atomic GB and GBC use it as well). This file never touches the LCD timing register and never writes flash.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

#ifdef HOST
void host_cmd(u16 v);
void host_dat(u16 v);
#define CMDW(v) host_cmd(v)
#define DATW(v) host_dat(v)
#define CYC() 0u
#define CYCON()
#else
#define CMDW(v) (*(volatile u16 *)0x60000000 = (v))
#define DATW(v) (*(volatile u16 *)0x60020000 = (v))
#define CYC() (*(volatile u32 *)0xE0001004u)
#define CYCON() do { *(volatile u32 *)0xE000EDFCu |= (1u << 24); *(volatile u32 *)0xE0001000u |= 1u; } while (0)
#endif

#define PTR(t, a) ((t *)(unsigned long)(u32)(a))

#ifdef CELL
#define CL_ST 80
#define CL_CELLS 336
#define CL_SPR 476
#define CL_HOLE 620
#define CL_POOL 652
#define CL_END 2768
#define CL_NSPR 12
#define CL_NHOLE 4
/* an RGB565 colour at 25/32 of its brightness (the odd rows of the screen) */
static u32 dim(u32 c) {
  u32 x = (c | (c << 16)) & 0x07E0F81Fu;
  x = (x * 25u) >> 5;
  x &= 0x07E0F81Fu;
  return (x | (x >> 16)) & 0xFFFFu;
}
static void fill(u8 *own, int w, int a, int b, int id, const int *hs, const int *he, int nm) {   /* own[a..b) = id, except where a hole of a sprite (hs[m]..he[m]) is */
  int m;
  if (a < 0) a = 0;
  if (b > w) b = w;
  for (; a < b; a++) {
    for (m = 0; m < nm; m++) if (a >= hs[m] && a < he[m]) break;
    if (m == nm) own[a] = (u8)id;
  }
}
#endif

int zn(int op, int tbl, int unused) {
  const int *P = PTR(const int, tbl);
  (void)unused;
  if (op == 0) return 0x5A4E4154;
#ifdef CELL
  if (op == 3) {      /* a number that stays the same while the picture (the rows of P[0], P[1] and P[2]) and the table are the same: the game sends the screen again only when it changed */
    const u8 *s = PTR(const u8, P[0]), *T = PTR(const u8, tbl);
    int n = (P[1] * P[6]) >> 3, hh = P[2], r, i;
    u32 c = 2166136261u;
    if (P[1] < 4 || P[1] > 400 || hh < 1 || hh > 320 || (P[6] != 2 && P[6] != 4) || P[5] < n || P[15] < CL_END) return -1;
    for (r = 0; r < hh; r++, s += P[5]) for (i = 0; i < n; i++) c = (c ^ s[i]) * 16777619u;
    for (i = 0; i < CL_END; i++) c = (c ^ T[i]) * 16777619u;
    return (int)c;
  }
  if (op == 2) {
    const u8 *src = PTR(const u8, P[0]);
    const u8 *B = PTR(const u8, tbl);
    const u16 *UI = PTR(const u16, P[7]);
    const u16 *ST = (const u16 *)(B + CL_ST);
    const u8 *rec[CL_NSPR], *sptr[CL_NSPR];
    int sx0[CL_NSPR], sx1[CL_NSPR], srow[CL_NSPR], hs[8], he[8];
    int w = P[1], h = P[2], x = P[3], y = P[4], stride = P[5], bpp = P[6], lsb = P[9], mask = P[10] ? P[10] : 3;
    int nsp = P[11], scx = P[12], scy = P[13], sch = P[14], nh = P[8], per = 8 / bpp, r, i, k, j, cw = 34, nc = 10, rs = 4;
    u8 own[400];
    if (w < 4 || w > 400 || h < 1 || x < 0 || y < 0 || x + w > 480 || y + h > 320 || (bpp != 2 && bpp != 4) || nsp < 0 || nsp > CL_NSPR || nh < 0 || nh > CL_NHOLE || P[15] < CL_END || mask != 3 || sch < 0 || sch > 224) return -1;
    if (sch == 94) { cw = 22; nc = 4; rs = 3; }
    for (k = 0; k < nsp; k++) {      /* a sprite whose record is not all in the pool is left out (the scene shows there); its outline is read only up to the end of the record */
      const short *sp = (const short *)(B + CL_SPR + k * 12);
      int hh = (u16)sp[2], ww = (u16)sp[3], off = (u16)sp[4], len = (u16)sp[5], n;
      const u8 *q = B + CL_POOL + off;
      rec[k] = 0;
      if (len < 5 || len > CL_END - CL_POOL - off) continue;
      n = q[1];
      if (q[0] != 255 || n < 1 || n > 10 || ww < 1 || ww > 255 || hh < 1 || hh > 255) continue;
      sptr[k] = q + 4 + n * 8 + ((((ww + 7) >> 3) * ((hh + 7) >> 3) + 1) >> 1);
      if (sptr[k] >= q + len || sptr[k][0] > 8) continue;
      sptr[k] += 1 + 4 * sptr[k][0];      /* the holes (rectangles inside the outline where the scene shows through) come before the outline: [count][row0 row1 x0 x1] ... */
      if (sptr[k] > q + len) continue;
      rec[k] = q;
      sx0[k] = sx1[k] = 0; srow[k] = -1;
    }
    CMDW(0x2A);
    DATW(0); DATW(0); DATW(1); DATW(0xDF);
    CMDW(0x2B);
    DATW(0); DATW(0); DATW(1); DATW(0x3F);
    CMDW(0x2C);
    for (r = 0; r < 320; r++) {
      const u8 *s;
      int odd = r & 1, pr = r - y;
      u16 bg = UI[odd << 2];
      if (pr < 0 || pr >= h) { for (i = 0; i < 480; i++) DATW(bg); continue; }
      s = src + pr * stride;
      for (i = 0; i < x; i++) DATW(bg);
      for (i = 0; i < w; i++) own[i] = 0;
      if (sch > 0 && pr >= scy && pr < scy + sch) {
        const u8 *cl = B + CL_CELLS + ((pr - scy) >> rs) * nc;
        for (j = 0; j < nc; j++) fill(own, w, scx + j * cw, scx + j * cw + cw, 1 + (cl[j] & 31), 0, 0, 0);
      }
      for (k = 0; k < nsp; k++) {
        const short *sp = (const short *)(B + CL_SPR + k * 12);
        int sy = sp[1], hh = (u16)sp[2], cols = ((u16)sp[3] + 7) >> 3;
        const u8 *q = rec[k];
        if (q && pr >= sy && pr < sy + hh) {
          int n = q[1], rr = pr - sy, cr = (rr >> 3) * cols, a0, a1, nm = 0;
          const u8 *mp = q + 4 + n * 8, *e = mp + ((cols * ((hh + 7) >> 3) + 1) >> 1);
          for (j = *e++; j > 0; j--, e += 4) if (rr >= e[0] && rr < e[1]) { hs[nm] = sp[0] + e[2]; he[nm++] = sp[0] + e[3]; }
          while (srow[k] < rr && sptr[k] < q + (u16)sp[5]) {       /* the outline, a row at a time (the first row of a sprite that starts above the picture is found by going down from its top) */
            u32 b = *sptr[k]++;
            if (b == 255) { sx0[k] = sptr[k][0]; sx1[k] = sptr[k][1]; sptr[k] += 2; }
            else { sx0[k] += (int)(b >> 4) - 7; sx1[k] += (int)(b & 15) - 7; }
            srow[k]++;
          }
          a0 = sx0[k]; a1 = sx1[k];
          if (a0 < 0) a0 = 0;
          if (a1 > cols * 8) a1 = cols * 8;
          for (j = a0 >> 3; j < cols && j * 8 < a1; j++) {
            int p = cr + j, id = (mp[p >> 1] >> ((p & 1) * 4)) & 15, b0 = j * 8, b1 = b0 + 8;
            if (b0 < a0) b0 = a0;
            if (b1 > a1) b1 = a1;
            if (id && id <= n) fill(own, w, sp[0] + b0, sp[0] + b1, 33 + k * 16 + id, hs, he, nm);
          }
        }
      }
      for (k = 0; k < nh; k++) {
        const short *hp = (const short *)(B + CL_HOLE + k * 8);
        if (pr >= hp[1] && pr <= hp[3]) fill(own, w, hp[0], hp[2] + 1, 0, 0, 0, 0);
      }
      for (i = 0; i < w; i += per) {
        u32 b = *s++;
        for (k = 0; k < per; k++) {
          u32 v = (b >> (lsb ? k * bpp : 8 - bpp * (k + 1))) & 3u, id = own[i + k], c;
          if (id) { c = (id <= 32 ? ST + ((id - 1) << 2) : (const u16 *)(rec[(id - 33) >> 4] + 4 + (((id - 33) & 15) - 1) * 8))[v]; if (odd) c = dim(c); if (!c) c = bg; }   /* a colour of 0 is the background of the game (the OS's own) */
          else c = UI[(odd << 2) + v];
          DATW((u16)c);
        }
      }
      for (i = x + w; i < 480; i++) DATW(bg);
    }
    return 1;
  }
#endif
  if (op != 1) return 0;
#if !defined(CELL) || defined(OP1)
  {
    const u8 *src = PTR(const u8, P[0]);
    const u16 *T = PTR(const u16, P[7]);
    int w = P[1], h = P[2], x = P[3], y = P[4], stride = P[5], bpp = P[6], bh = P[8], lsb = P[9];
    int per = 8 / bpp, mask = P[10] ? P[10] : (1 << bpp) - 1, ncol = mask + 1, r, i, k;
    u32 c0;
    if (w < per || h < 1 || bh < 1 || (bpp != 2 && bpp != 4)) return -1;
    CYCON();
    c0 = CYC();
    CMDW(0x2A);
    DATW((u16)(x >> 8)); DATW((u16)(x & 255));
    DATW((u16)((x + w - 1) >> 8)); DATW((u16)((x + w - 1) & 255));
    CMDW(0x2B);
    DATW((u16)(y >> 8)); DATW((u16)(y & 255));
    DATW((u16)((y + h - 1) >> 8)); DATW((u16)((y + h - 1) & 255));
    CMDW(0x2C);
    for (r = 0; r < h; r++) {
      const u16 *t = T + ((r / bh) * 2 + ((y + r) & 1)) * ncol;
      const u8 *s = src + r * stride;
      for (i = 0; i < w; i += per) {
        u32 b = *s++;
        for (k = 0; k < per; k++) DATW(t[(b >> (lsb ? k * bpp : 8 - bpp * (k + 1))) & mask]);
      }
    }
    return (int)(CYC() - c0);
  }
#else
  return -1;
#endif
}
