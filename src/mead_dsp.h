// Mead - silnik (przeniesiony 1:1 z mead_v4.jsfx)
#pragma once
#include <cmath>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include "mead_params.h"

namespace mead {

constexpr double kPi = 3.14159265358979323846;
constexpr float kQ = 0.70710678f;

struct Bq {
    float c0 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0, z1 = 0, z2 = 0;
    void set(int t, double f, double g, double q, double sr) {
        const double w = 2 * kPi * std::fmin(f, 0.45 * sr) / sr, c = std::cos(w), al = std::sin(w) / (2 * q),
                     am = std::pow(10.0, g / 40), s = 2 * std::sqrt(am) * al;
        double b0 = 1, b1 = 0, b2 = 0, a0 = 1, a1 = 0, a2 = 0;
        if (t == 0)      { b0 = (1 + c) / 2; b1 = -(1 + c); b2 = b0; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; }
        else if (t == 4) { b0 = (1 - c) / 2; b1 = 1 - c; b2 = b0; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; }
        else if (t == 5) { b0 = 1 - al; b1 = -2 * c; b2 = 1 + al; a0 = 1 + al; a1 = -2 * c; a2 = 1 - al; }
        else if (t == 1) { b0 = 1 + al * am; b1 = -2 * c; b2 = 1 - al * am; a0 = 1 + al / am; a1 = -2 * c; a2 = 1 - al / am; }
        else if (t == 2) { b0 = am * ((am + 1) + (am - 1) * c + s); b1 = -2 * am * ((am - 1) + (am + 1) * c); b2 = am * ((am + 1) + (am - 1) * c - s);
                           a0 = (am + 1) - (am - 1) * c + s; a1 = 2 * ((am - 1) - (am + 1) * c); a2 = (am + 1) - (am - 1) * c - s; }
        else             { b0 = am * ((am + 1) - (am - 1) * c + s); b1 = 2 * am * ((am - 1) - (am + 1) * c); b2 = am * ((am + 1) - (am - 1) * c - s);
                           a0 = (am + 1) + (am - 1) * c + s; a1 = -2 * ((am - 1) + (am + 1) * c); a2 = (am + 1) + (am - 1) * c - s; }
        c0 = (float)(b0 / a0); c1 = (float)(b1 / a0); c2 = (float)(b2 / a0); d1 = (float)(a1 / a0); d2 = (float)(a2 / a0);
    }
    inline float run(float x) {
        const float y = c0 * x + z1;
        z1 = c1 * x - d1 * y + z2;
        z2 = c2 * x - d2 * y;
        return y;
    }
};

// przester; w Mix z antyaliasingiem, wynik zawsze ograniczony
struct Sat {
    float px = 0;
    inline float run(float x, float d, bool hq) {
        const float u = x * d;
        const float y = hq ? (u + px) / (std::sqrt(1 + 0.35f * u * u) + std::sqrt(1 + 0.35f * px * px))
                           : u / std::sqrt(1 + 0.35f * u * u);
        px = u;
        return y;
    }
};

struct Engine {
    static constexpr int kMask = 32767, kLine = 16384;
    float p[kNumParams];
    unsigned listen = 0;          // bity 2..7: stopa, dol, srodek, gora, overheady, pokojowe
    double geo[8] = {-1};
    float gs[9] = {0};            // wygladzane: suchy, stopa, dol, srodek, gora, oh, pokoj, poziom, blend
    double sr = 44100;

    float b0[kMask + 1], b1[kMask + 1], b2[kMask + 1], b3[kMask + 1], bk[kMask + 1];
    float fdn[8][kLine];
    int tdel[16][64]; float tgn[16][64]; int ntap[16];
    int ddel[12]; float dgn[12];
    float lpz[8], fz[8], tmp[8], fgn[8]; int flen[8];
    float snd[8];

    Bq xa, xb, xc, xd, ya, yb, yc, yd, za, zb, zc, zd, apl1, apl2, apr1, apr2, bpl1, bpl2, bpr1, bpr2;
    Bq s0a, s0b, s0c, s1a, s1b, s1c, s1d, s1e, s2a, s2b, s2c, m0, m1a, m1b, m2;
    Bq k0, kbody, k1, k2, k3, k4, de1, de2, aa1, aa2, po1, po2, rhl, rhr, ohl, ohr;
    Sat sd0, sd1, sd2, sk, skr;

    int mode = 1, modeold = -1, nl = 8, predel = 0, wp = 0, fw = 0;
    float tnorm, kdamp, koh, krm, kref, kthr, erel, ksend, pkrel, gup, gdn, sstep, gdry, gkk, g0, g1, g2, goh, grm,
          p0l, p0r, p1l, p1r, p2l, p2r, gtail, gout, blend, cthr, ck, cmk, cup, cdn, dr0, dr1, dr2, dr3, mk0, mk1, mk2, mk3;
    double srs, sph = 0; bool crushon = false;
    float shold = 0, kenv = 0, kpk = 0, kg = 0, cenv = 0, cpk = 0;
    // pokoj
    double wd, ln, ht, beta, rt, damp, tsc, mx[12], mdc[4];

    void reset(double rate) {
        sr = rate;
        std::memset(b0, 0, sizeof b0); std::memset(b1, 0, sizeof b1); std::memset(b2, 0, sizeof b2);
        std::memset(b3, 0, sizeof b3); std::memset(bk, 0, sizeof bk); std::memset(fdn, 0, sizeof fdn);
        std::memset(lpz, 0, sizeof lpz); std::memset(fz, 0, sizeof fz); std::memset(tmp, 0, sizeof tmp);
        modeold = -1; geo[0] = -1;
        update();
        const float t[9] = {gdry, gkk, g0, g1, g2, goh, grm, gout, blend};
        std::memcpy(gs, t, sizeof gs);
    }
    static float db(float v) { return v <= -60 ? 0.0f : (float)std::pow(10.0, v / 20.0); }
    static double image(int i, double v, double len) { return (i & 1) ? (i + 1) * len - v : i * len + v; }

    void taps(int m, int src, double sx, double sy, double sz, int maxo) {
        const double px = mx[m * 3], py = mx[m * 3 + 1], pz = mx[m * 3 + 2];
        const int idx = m * 4 + src;
        int n = 0; double e = 0, e2 = 0;
        for (int i = -maxo; i <= maxo; ++i)
        for (int j = -maxo; j <= maxo; ++j)
        for (int k = -maxo; k <= maxo; ++k) {
            const int o = std::abs(i) + std::abs(j) + std::abs(k);
            if (o < 1 || o > 3) continue;
            const double ex = image(i, sx, wd);
            const double ey = (j & 1) ? (j + 1) * ln - sy : j * ln + sy;
            const double ez = (k & 1) ? (k + 1) * ht - sz : k * ht + sz;
            const double d = std::sqrt((px - ex) * (px - ex) + (py - ey) * (py - ey) + (pz - ez) * (pz - ez));
            const double g = std::pow(beta, o) * mdc[m] / std::fmax(d, 0.5);
            if (o <= 2) e2 += g * g;
            if (o <= maxo && n < 64) {
                tdel[idx][n] = (int)std::fmin(kMask, std::floor(std::fmax(0.0, d - 0.25) / 343 * sr));
                tgn[idx][n] = (float)g; e += g * g; ++n;
            }
        }
        double g = e > 0 ? std::sqrt(std::fmax(e2, e) / e) : 1;
        if (maxo == 3) g = std::sqrt(e2 / e);
        for (int i = 0; i < n; ++i) tgn[idx][i] *= (float)g;
        ntap[idx] = n;
    }

    void update() {
        mode = (int)p[p_mode];
        const int room = (int)p[p_room];
        static const double R[4][7] = {{3.4, 4.2, 2.5, 0.55, 0.30, 4500, 0.55}, {6.0, 8.0, 3.5, 0.62, 0.60, 5500, 0.85},
                                       {4.6, 9.0, 2.3, 0.86, 1.10, 6500, 0.80}, {11, 16, 6.0, 0.76, 1.80, 4800, 1.60}};
        wd = R[room][0]; ln = R[room][1]; ht = R[room][2]; beta = R[room][3]; rt = R[room][4]; damp = R[room][5]; tsc = R[room][6];
        const double sc = p[m_size] / 100; wd *= sc; ln *= sc; ht *= sc; tsc *= sc; ht = std::fmax(ht, 2.0);
        beta = std::fmin(0.94, std::fmax(0.2, beta + p[m_wall] * 0.035));
        damp *= std::pow(2.0, p[m_wall] / 8);
        rt *= p[m_dec] / 100;
        const double ky = std::fmin(std::fmax(1.1, ln * 0.25), ln * 0.5);
        const double dist = std::fmin(p[r_dist], ln - ky - 0.3);
        const double oz = std::fmin(p[o_h], ht - 0.25), ox = std::fmin(0.1 + p[o_w] * 0.1, wd / 2 - 0.2),
                     rx = std::fmin(p[r_w] / 6, wd / 2 - 0.3);
        const double mics[12] = {-ox, ky - 0.1, oz, ox, ky - 0.1, oz, -rx, ky + dist, 1.4, rx, ky + dist * 1.08, 1.6};
        std::memcpy(mx, mics, sizeof mx);
        snd[0] = p[a_oh] / 10; snd[1] = p[b_oh] / 10; snd[2] = p[c_oh] / 10;
        snd[4] = p[a_rm] / 10; snd[5] = p[b_rm] / 10; snd[6] = p[c_rm] / 10;
        const int maxo = mode == 0 ? 1 : mode == 1 ? 2 : 3;
        static const double pos[9] = {0, 0.15, 0.35, -0.30, -0.15, 0.70, 0.55, 0, 1.05};
        const double now[8] = {(double)mode, (double)room, p[r_dist], p[o_h], p[o_w], p[r_w], p[m_size], p[m_wall]};
        const bool moved = std::memcmp(now, geo, sizeof geo) != 0;
        std::memcpy(geo, now, sizeof geo);
        for (int m = 0; moved && m < 4; ++m) {
            const double px = mx[m * 3], py = mx[m * 3 + 1], pz = mx[m * 3 + 2];
            const double dc = std::sqrt(px * px + (py - ky) * (py - ky) + (pz - 0.7) * (pz - 0.7));
            mdc[m] = dc;
            for (int s = 0; s < 3; ++s) {
                const double dx = px - pos[s * 3], dy = py - (ky + pos[s * 3 + 1]), dz = pz - pos[s * 3 + 2];
                const double d = std::sqrt(dx * dx + dy * dy + dz * dz);
                ddel[m * 3 + s] = (int)std::fmin(kMask, std::floor(std::fmax(0.0, d - 0.25) / 343 * sr));
                dgn[m * 3 + s] = (float)(dc / std::fmax(d, 0.3));
            }
            if (mode == 2)
                for (int s = 0; s < 3; ++s) taps(m, s + 1, pos[s * 3], ky + pos[s * 3 + 1], pos[s * 3 + 2], maxo);
            else
                taps(m, 0, 0, ky, 0.7, maxo);
        }
        static const int F[8] = {1123, 1361, 1559, 1801, 2053, 2311, 2617, 2903};
        nl = mode == 0 ? 4 : 8;
        for (int i = 0; i < 8; ++i) {
            flen[i] = (int)std::fmin(16000, std::floor(F[i] * tsc * sr / 48000));
            fgn[i] = (float)std::pow(10.0, -3 * flen[i] / (rt * sr));
        }
        tnorm = mode == 0 ? 1.4142f : 1;
        predel = (int)std::fmin(kMask, std::floor((0.008 + 0.004 * wd / 3 + p[m_pre] / 1000) * sr));
        kdamp = (float)std::exp(-2 * kPi * std::fmin(damp, 0.45 * sr) / sr);
        koh = (float)std::exp(-2 * kPi * std::fmin(p[o_br], 0.45 * sr) / sr);
        krm = (float)std::exp(-2 * kPi * 9000 / sr);
        kref = (float)std::exp(-2 * kPi * std::fmin(damp * 1.3, 0.45 * sr) / sr);
        rhl.set(0, p[r_lc], 0, kQ, sr); rhr.set(0, p[r_lc], 0, kQ, sr);
        ohl.set(0, 70, 0, kQ, sr); ohr.set(0, 70, 0, kQ, sr);

        const double f1 = p[x1], f2 = p[x2];
        for (Bq* q : {&xa, &xb}) q->set(4, f1, 0, kQ, sr);
        for (Bq* q : {&xc, &xd}) q->set(0, f1, 0, kQ, sr);
        for (Bq* q : {&ya, &yb, &za, &zb}) q->set(4, f2, 0, kQ, sr);
        for (Bq* q : {&yc, &yd, &zc, &zd}) q->set(0, f2, 0, kQ, sr);
        for (Bq* q : {&apl1, &apr1, &bpl1, &bpr1}) q->set(5, f1, 0, kQ, sr);
        for (Bq* q : {&apl2, &apr2, &bpl2, &bpr2}) q->set(5, f2, 0, kQ, sr);

        double t = std::pow(2.0, p[a_tune] / 12); s0a.set(0, 38 * t, 0, 0.9, sr); s0b.set(1, 72 * t, 3, 1.2, sr); s0c.set(1, 380 * t, -3, 1.0, sr);
        t = std::pow(2.0, p[b_tune] / 12); s1a.set(0, 90 * t, 0, 0.8, sr); s1b.set(1, 210 * t, 2, 1.2, sr); s1c.set(1, 900 * t, -1.5, 1.0, sr);
        s1d.set(1, 4000 * t, 2, 1.2, sr); s1e.set(4, 9500 * t, 0, kQ, sr);
        t = std::pow(2.0, p[c_tune] / 12); s2a.set(0, 500 * t, 0, kQ, sr); s2b.set(1, 5500 * t, 1.5, 1.0, sr); s2c.set(4, 13500 * t, 0, kQ, sr);
        m0.set(3, 100, 3, 0.7, sr); m1a.set(3, 160, 1.5, 0.7, sr); m1b.set(1, 5500, 3, 1.0, sr); m2.set(2, 10000, 1.5, 0.7, sr);
        dr0 = std::pow(10.0f, p[a_drive] * 0.12f); dr1 = std::pow(10.0f, p[b_drive] * 0.12f);
        dr2 = std::pow(10.0f, p[c_drive] * 0.12f); dr3 = std::pow(10.0f, p[k_drive] * 0.12f);
        mk0 = 1 / std::sqrt(dr0); mk1 = 1 / std::sqrt(dr1); mk2 = 1 / std::sqrt(dr2); mk3 = 1 / std::sqrt(dr3);

        const double bt = p[k_pos] / 10; t = std::pow(2.0, p[k_tune] / 12);
        const int kt = (int)p[k_type];
        if (kt == 0) { k1.set(3, 85 * t, 5, 0.8, sr); k2.set(1, 420, -5, 0.9, sr); k3.set(1, 4000, 4 + 4 * bt, 1.1, sr); k4.set(4, 7000, 0, kQ, sr); }
        if (kt == 1) { k1.set(3, 60 * t, 3, 0.7, sr); k2.set(1, 300, -1, 0.8, sr); k3.set(1, 3500, 4 * bt, 0.8, sr); k4.set(4, 12000, 0, kQ, sr); }
        if (kt == 2) { k1.set(3, 75 * t, 4, 0.7, sr); k2.set(1, 350, -2, 0.8, sr); k3.set(1, 3000, -2 + 5 * bt, 0.9, sr); k4.set(4, 3500 + 3500 * bt, 0, kQ, sr); }
        k0.set(0, 28 * t, 0, 0.8, sr); kbody.set(1, 65 * t, 4 - 4 * bt, 1.0, sr);
        kthr = 0.75f - p[k_sens] * 0.065f;
        erel = (float)std::exp(-1 / (p[k_time] * 0.001 * sr));
        ksend = p[k_room] / 10;
        de1.set(4, 100, 0, 0.54, sr); de2.set(4, 100, 0, 1.3, sr);
        pkrel = (float)std::exp(-1 / (4 * sr)); gup = (float)(1 - std::exp(-1 / (0.0005 * sr))); gdn = (float)(1 - std::exp(-1 / (0.05 * sr)));

        crushon = p[s_rate] < 44 || p[s_bits] < 16 || p[s_filt] < 19900;
        srs = p[s_rate] * 1000.0; sstep = (float)std::pow(2.0, p[s_bits] - 1);
        aa1.set(4, srs * 0.47, 0, mode == 2 ? 0.54 : kQ, sr); aa2.set(4, srs * 0.47, 0, 1.3, sr);
        po1.set(4, p[s_filt], 0, 0.6, sr); po2.set(4, p[s_filt], 0, 0.6, sr);

        const unsigned mask = listen;
        auto on = [mask](int c) { return (mask == 0 || ((mask >> c) & 1u)) ? 1.0f : 0.0f; };
        gdry = db(p[p_dry]) * on(1);
        gkk = db(p[k_lev]) * on(2);
        const float gnear = std::pow(10.0f, p[p_near] * 0.03f), gfar = 1 / gnear;
        g0 = db(p[a_lev]) * gnear * on(3); g1 = db(p[b_lev]) * gnear * on(4); g2 = db(p[c_lev]) * gnear * on(5);
        goh = db(p[o_lev]) * 0.6f * on(6);
        grm = db(p[r_lev]) * 0.6f * gfar * on(7);
        p0l = std::sqrt(0.5f * (1 - p[a_pan] / 10)); p0r = std::sqrt(0.5f * (1 + p[a_pan] / 10));
        p1l = std::sqrt(0.5f * (1 - p[b_pan] / 10)); p1r = std::sqrt(0.5f * (1 + p[b_pan] / 10));
        p2l = std::sqrt(0.5f * (1 - p[c_pan] / 10)); p2r = std::sqrt(0.5f * (1 + p[c_pan] / 10));
        gtail = p[m_tail] / 10 * 0.55f;
        gout = (float)std::pow(10.0, p[p_out] / 20);
        blend = p[p_blend] / 100;
        cthr = 0.25f; ck = p[r_comp] / 10 * 0.85f; cmk = std::pow(1 / cthr, ck * 0.6f);
        cup = (float)(1 - std::exp(-1 / (0.005 * sr))); cdn = (float)(1 - std::exp(-1 / (0.1 * sr)));
        if (mode != modeold) { std::memset(fdn, 0, sizeof fdn); modeold = mode; }
    }

    inline float refl(int idx, const float* buf) const {
        float y = 0;
        for (int k = 0, n = ntap[idx]; k < n; ++k) y += buf[(wp - tdel[idx][k]) & kMask] * tgn[idx][k];
        return y;
    }
    inline float mic(int m, int send) {
        const float kick = b3[(wp - ddel[m * 3]) & kMask] * dgn[m * 3];
        float y = b0[(wp - ddel[m * 3]) & kMask] * dgn[m * 3] * snd[send];
        y += b1[(wp - ddel[m * 3 + 1]) & kMask] * dgn[m * 3 + 1] * snd[send + 1];
        y += b2[(wp - ddel[m * 3 + 2]) & kMask] * dgn[m * 3 + 2] * snd[send + 2];
        y += kick;
        float r;
        if (mode == 2)
            r = refl(m * 4 + 1, b0) * snd[4] + refl(m * 4 + 1, b3) + refl(m * 4 + 2, b1) * snd[5] + refl(m * 4 + 3, b2) * snd[6];
        else
            r = refl(m * 4, bk);
        lpz[m + 4] = r + (lpz[m + 4] - r) * kref;
        return y + lpz[m + 4];
    }

    void process(const float* inL, const float* inR, float* outL, float* outR, int frames) {
        const bool hq = mode == 2;
        const float to[9] = {gdry, gkk, g0, g1, g2, goh, grm, gout, blend};
        float st[9]; for (int k = 0; k < 9; ++k) st[k] = frames > 0 ? (to[k] - gs[k]) / frames : 0;
        for (int i = 0; i < frames; ++i) {
            float ol = inL[i], orr = inR[i];
            if (!(std::fabs(ol) < 16.0f)) ol = 0;      // takze NaN
            if (!(std::fabs(orr) < 16.0f)) orr = 0;
            for (int k = 0; k < 9; ++k) gs[k] += st[k];
            const float sdry = gs[0], skk = gs[1], s0 = gs[2], s1 = gs[3], s2 = gs[4], soh = gs[5], srm = gs[6], sout = gs[7], sbl = gs[8];
            float inl = ol, inr = orr;
            if (crushon) {
                float mono = 0.5f * (inl + inr); const float side = 0.5f * (inl - inr);
                mono = aa1.run(mono); if (hq) mono = aa2.run(mono);
                sph += srs / sr;
                if (sph >= 1) {
                    sph -= std::floor(sph);
                    shold = p[s_bits] < 16 ? std::floor(std::fmin(std::fmax(mono, -1.0f), 1.0f) * sstep + 0.5f) / sstep : mono;
                }
                mono = po1.run(shold); if (mode != 0) mono = po2.run(mono);
                inl = mono + side; inr = mono - side;
            }
            const float x = 0.5f * (inl + inr) + 1e-18f;

            float kk = 0, ksr = 0;
            if (gkk > 0 || skk > 1e-5f || ksend > 0) {
                const float key = std::fabs(de2.run(de1.run(x)));
                kenv = key > kenv ? key : kenv * erel;
                kpk = std::fmax(kenv, kpk * pkrel);
                const float want = (kenv > kpk * kthr && kenv > 0.003f) ? 1.0f : 0.08f;
                kg += (want - kg) * (want > kg ? gup : gdn);
                const float kspk = kbody.run(k0.run(x));
                if (gkk > 0 || skk > 1e-5f) kk = sk.run(k4.run(k3.run(k2.run(k1.run(kspk)))) * kg, dr3, hq) * mk3;
                ksr = skr.run(kspk * kg, dr3, hq) * mk3 * ksend;
            }
            inl = apl2.run(apl1.run(inl)); inr = apr2.run(apr1.run(inr));

            float lo = xb.run(xa.run(x));
            const float rest = xd.run(xc.run(x));
            const float md = yb.run(ya.run(rest));
            const float hi = yd.run(yc.run(rest));
            lo = zb.run(za.run(lo)) + zd.run(zc.run(lo));
            const float v0 = sd0.run(s0c.run(s0b.run(s0a.run(lo))), dr0, hq) * mk0;
            const float v1 = sd1.run(s1e.run(s1d.run(s1c.run(s1b.run(s1a.run(md))))), dr1, hq) * mk1;
            const float v2 = sd2.run(s2c.run(s2b.run(s2a.run(hi))), dr2, hq) * mk2;
            b0[wp] = v0; b1[wp] = v1; b2[wp] = v2; b3[wp] = ksr;
            bk[wp] = v0 * snd[4] + v1 * snd[5] + v2 * snd[6] + ksr;

            const float c0m = m0.run(v0) * s0, c1m = m1b.run(m1a.run(v1)) * s1, c2m = m2.run(v2) * s2;
            float wl = inl * sdry + c0m * p0l + c1m * p1l + c2m * p2l + kk * skk;
            float wr = inr * sdry + c0m * p0r + c1m * p1r + c2m * p2r + kk * skk;

            if (goh > 0 || soh > 1e-5f) {
                const float oa = mic(0, 0), ob = mic(1, 0);
                lpz[0] = oa + (lpz[0] - oa) * koh; lpz[1] = ob + (lpz[1] - ob) * koh;
                wl += ohl.run(lpz[0]) * soh; wr += ohr.run(lpz[1]) * soh;
            }
            if (grm > 0 || srm > 1e-5f) {
                const float fin = bk[(wp - predel) & kMask] * 0.5f;
                float sum = 0;
                for (int j = 0; j < nl; ++j) {
                    const float o = fdn[j][(fw - flen[j]) & (kLine - 1)];
                    fz[j] = o + (fz[j] - o) * kdamp;
                    tmp[j] = fz[j] * fgn[j];
                    sum += tmp[j];
                }
                sum *= 2.0f / nl;
                for (int j = 0; j < nl; ++j) fdn[j][fw] = tmp[j] - sum + fin + 1e-18f;
                fw = (fw + 1) & (kLine - 1);
                float tl, tr;
                if (nl == 8) { tl = tmp[0] - tmp[2] + tmp[4] - tmp[6]; tr = tmp[1] - tmp[3] + tmp[5] - tmp[7]; }
                else { tl = tmp[0] - tmp[2]; tr = tmp[1] - tmp[3]; }
                float ra = mic(2, 4), rb = mic(3, 4);
                lpz[2] = ra + (lpz[2] - ra) * krm; lpz[3] = rb + (lpz[3] - rb) * krm;
                ra = rhl.run(lpz[2] + tl * gtail * tnorm); rb = rhr.run(lpz[3] + tr * gtail * tnorm);
                if (ck > 0) {
                    const float a = std::fmax(std::fabs(ra), std::fabs(rb));
                    cenv += (a - cenv) * (a > cenv ? cup : cdn);
                    cpk = std::fmax(cenv, cpk * pkrel);
                    const float cg = cenv > cpk * cthr ? std::pow(cpk * cthr / cenv, ck) : 1.0f;
                    ra *= cg * cmk; rb *= cg * cmk;
                }
                wl += ra * srm; wr += rb * srm;
            }
            wp = (wp + 1) & kMask;
            float yl = bpl2.run(bpl1.run(ol)) * (1 - sbl) + wl * sout * sbl;
            float yr = bpr2.run(bpr1.run(orr)) * (1 - sbl) + wr * sout * sbl;
            // zabezpieczenie: zaden strzal nie przejdzie dalej
            if (!(std::fabs(yl) < 4.0f)) yl = 0;
            if (!(std::fabs(yr) < 4.0f)) yr = 0;
            outL[i] = yl; outR[i] = yr;
        }
        std::memcpy(gs, to, sizeof gs);
    }
};
} // namespace mead
