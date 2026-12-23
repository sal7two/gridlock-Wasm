#pragma once
#ifdef __EMSCRIPTEN__

#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>
#include <emscripten.h>
#include <emscripten/html5.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#ifndef GL_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#endif
#ifndef GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT 0x84FF
#endif

// WebGL2 runtime capability flags populated once context is created
static bool gWasmFloatRT = false;
static bool gWasmHalfFloatRT = false;
static bool gWasmAniso = false;
static float gWasmMaxAniso = 1.f;
static bool gWasmTouchUi = false;
static int gLite = 0;  // 1 on phones and tablets, whose browsers close a page that asks for much memory; 2 once that has happened

static inline void glDrawBuffer(GLenum buf) { glDrawBuffers(1, &buf); }

static inline void glMultiDrawArrays(GLenum mode, const GLint *first, const GLsizei *count, GLsizei drawcount) {
  for (GLsizei i = 0; i < drawcount; i++)
    if (count[i] > 0) glDrawArrays(mode, first[i], count[i]);
}

// Strict WebGL2 (internalFormat, format, type) mapping for empty render-target textures
static inline void wasmTargetSpec(GLenum &ifmt, GLenum &fmt, GLenum &type) {
  if (!gWasmFloatRT && !gWasmHalfFloatRT) {
    if (ifmt == GL_RGBA16F || ifmt == GL_R11F_G11F_B10F || ifmt == GL_RG16F || ifmt == GL_R32F) ifmt = GL_RGBA8;
  } else if (!gWasmFloatRT && gWasmHalfFloatRT) {
    if (ifmt == GL_R32F) ifmt = GL_R16F;
    if (ifmt == GL_R11F_G11F_B10F) ifmt = GL_RGBA16F;
  }
  switch (ifmt) {
    case GL_RGBA16F:
      fmt = GL_RGBA;
      type = GL_HALF_FLOAT;
      break;
    case GL_R11F_G11F_B10F:
      fmt = GL_RGB;
      type = GL_HALF_FLOAT;
      break;
    case GL_RG16F:
      fmt = GL_RG;
      type = GL_HALF_FLOAT;
      break;
    case GL_R16F:
      fmt = GL_RED;
      type = GL_HALF_FLOAT;
      break;
    case GL_R32F:
      fmt = GL_RED;
      type = GL_FLOAT;
      break;
    case GL_RGBA32F:
      fmt = GL_RGBA;
      type = GL_FLOAT;
      break;
    case GL_RGBA8:
      fmt = GL_RGBA;
      type = GL_UNSIGNED_BYTE;
      break;
    case GL_RG8:
      fmt = GL_RG;
      type = GL_UNSIGNED_BYTE;
      break;
    case GL_R8:
      fmt = GL_RED;
      type = GL_UNSIGNED_BYTE;
      break;
    case GL_DEPTH_COMPONENT32F:
      fmt = GL_DEPTH_COMPONENT;
      type = GL_FLOAT;
      break;
    case GL_DEPTH_COMPONENT24:
      fmt = GL_DEPTH_COMPONENT;
      type = GL_UNSIGNED_INT;
      break;
    default:
      fmt = GL_RGBA;
      type = GL_UNSIGNED_BYTE;
      break;
  }
}

// ============================================================================
//  CoreFoundation / CoreGraphics / CoreText compatibility backed by Canvas 2D
// ============================================================================

typedef uint16_t UniChar;
typedef uint16_t CGGlyph;
typedef const void *CFTypeRef;

struct CGPoint {
  double x, y;
};
struct CGSize {
  double width, height;
};
struct CGRect {
  CGPoint origin;
  CGSize size;
};
struct CGAffineTransform {
  double a, b, c, d, tx, ty;
};
static const CGAffineTransform CGAffineTransformIdentity = {1, 0, 0, 1, 0, 0};

static inline CGRect CGRectMake(double x, double y, double w, double h) { return {{x, y}, {w, h}}; }
static inline CGSize CGSizeMake(double w, double h) { return {w, h}; }

enum { kCFStringEncodingUTF8 = 0x08000100 };
enum { kCGImageAlphaNone = 0, kCGImageAlphaPremultipliedLast = 1 };
enum { kCGLineCapRound = 1 };
enum { kCGLineJoinRound = 1 };
enum { kCGBlendModeClear = 16 };
enum { kCGTextFill = 0, kCGTextFillStroke = 2 };
enum { kCTFontOrientationHorizontal = 1 };

static const int kCFBooleanTrueObj = 1;
static const int kCTFontAttributeNameObj = 2;
static const int kCTForegroundColorFromContextAttributeNameObj = 3;
static const void *kCFBooleanTrue = &kCFBooleanTrueObj;
static const void *kCTFontAttributeName = &kCTFontAttributeNameObj;
static const void *kCTForegroundColorFromContextAttributeName = &kCTForegroundColorFromContextAttributeNameObj;
static int kCFTypeDictionaryKeyCallBacks = 0;
static int kCFTypeDictionaryValueCallBacks = 0;

struct CFObj {
  virtual ~CFObj() = default;
};

struct CFStringObj : CFObj {
  std::string s;
  explicit CFStringObj(const char *p) : s(p ? p : "") {}
};
typedef CFStringObj *CFStringRef;

struct CTFontObj : CFObj {
  std::string name, css;
  double size = 16;
  double capH = 12;
};
typedef CTFontObj *CTFontRef;

struct CFDictObj : CFObj {
  CTFontRef font = nullptr;
};
typedef CFDictObj *CFDictionaryRef;

struct CFAttributedStringObj : CFObj {
  std::string text;
  CTFontRef font = nullptr;
};
typedef CFAttributedStringObj *CFAttributedStringRef;

struct CTLineObj : CFObj {
  std::string text;
  CTFontRef font = nullptr;
};
typedef CTLineObj *CTLineRef;

struct CGColorSpaceObj : CFObj {
  bool gray = false;
  explicit CGColorSpaceObj(bool g) : gray(g) {}
};
typedef CGColorSpaceObj *CGColorSpaceRef;

struct CGContextObj : CFObj {
  int jsId = 0;
  uint8_t *data = nullptr;
  int w = 0, h = 0, bpr = 0;
  bool gray = false;
  double tx = 0, ty = 0;
  int textMode = kCGTextFill;
};
typedef CGContextObj *CGContextRef;

// AudioUnit dummy handle (Web Audio replaces CoreAudio)
typedef void *AudioUnit;

// JS Canvas2D backend
EM_JS(void, js_cg_init_env, (), {
  if (window._cgInit) return;
  window._cgInit = true;
  window._cgNext = 1;
  window._cgMap = new Map();
  window._cgGrayPool = null;
  var mc = document.createElement('canvas');
  mc.width = 4; mc.height = 4;
  window._cgMeas = mc.getContext('2d');
  window._cgFontCss = function(name, size) {
    var sz = Math.max(1, size).toFixed(2) + 'px ';
    if (name.indexOf('CondensedBlack') >= 0 || name === 'Impact')
      return '900 ' + sz + 'Impact, "Arial Narrow", "Helvetica Neue", Arial, sans-serif';
    if (name.indexOf('Condensed') >= 0 || name.indexOf('DIN') >= 0)
      return '800 ' + sz + '"Arial Narrow", "Helvetica Neue", Impact, Arial, sans-serif';
    if (name.indexOf('Futura') >= 0)
      return '800 ' + sz + 'Futura, "Trebuchet MS", Arial, sans-serif';
    if (name.indexOf('Marker') >= 0 || name.indexOf('Brush') >= 0 || name.indexOf('Chalk') >= 0)
      return 'italic 700 ' + sz + '"Marker Felt", "Comic Sans MS", cursive, sans-serif';
    if (name.indexOf('Copperplate') >= 0 || name.indexOf('Rockwell') >= 0)
      return '700 ' + sz + 'Georgia, "Times New Roman", serif';
    if (name.indexOf('Menlo') >= 0)
      return '700 ' + sz + 'Menlo, Consolas, "Courier New", monospace';
    return '700 ' + sz + '"Helvetica Neue", Helvetica, Arial, sans-serif';
  };
});

EM_JS(int, js_cg_create, (int w, int h, int isGray), {
  var c, ctx;
  if (isGray && w <= 512 && h <= 512) {
    if (!window._cgGrayPool) window._cgGrayPool = document.createElement('canvas');
    c = window._cgGrayPool;
    if (c.width !== w) c.width = w;
    if (c.height !== h) c.height = h;
    ctx = c.getContext('2d', { willReadFrequently: true });
    ctx.setTransform(1, 0, 0, 1, 0, 0);
    ctx.globalCompositeOperation = 'source-over';
    ctx.globalAlpha = 1;
    ctx.fillStyle = '#000';
    ctx.fillRect(0, 0, w, h);
  } else {
    c = document.createElement('canvas');
    c.width = w; c.height = h;
    ctx = c.getContext('2d', { willReadFrequently: true });
    if (isGray) {
      ctx.fillStyle = '#000';
      ctx.fillRect(0, 0, w, h);
    } else {
      ctx.clearRect(0, 0, w, h);
    }
  }
  ctx.setTransform(1, 0, 0, -1, 0, h);
  var id = window._cgNext++;
  window._cgMap.set(id, { c: c, ctx: ctx, w: w, h: h, gray: !!isGray, pathOpen: false, pooled: !!(isGray && w <= 512 && h <= 512) });
  return id;
});

EM_JS(void, js_cg_sync, (int id, uint8_t *dst, int w, int h, int bpr, int isGray), {
  var o = window._cgMap.get(id);
  if (!o || !dst) return;
  var img = o.ctx.getImageData(0, 0, w, h).data;
  if (isGray) {
    var out = HEAPU8;
    for (var y = 0; y < h; y++) {
      var row = dst + y * bpr;
      var src = y * w * 4;
      for (var x = 0; x < w; x++) out[row + x] = img[src + x * 4];
    }
  } else if (bpr === w * 4) {
    HEAPU8.set(img, dst);
  } else {
    for (var y = 0; y < h; y++) {
      HEAPU8.set(img.subarray(y * w * 4, (y + 1) * w * 4), dst + y * bpr);
    }
  }
});

EM_JS(void, js_cg_release, (int id), {
  var o = window._cgMap.get(id);
  if (o) {
    if (!o.pooled) { o.c.width = 1; o.c.height = 1; }
    window._cgMap.delete(id);
  }
});

EM_JS(void, js_cg_rgb_fill, (int id, double r, double g, double b, double a), {
  var o = window._cgMap.get(id); if (!o) return;
  o.ctx.fillStyle = 'rgba(' + Math.round(r*255) + ',' + Math.round(g*255) + ',' + Math.round(b*255) + ',' + a.toFixed(4) + ')';
});
EM_JS(void, js_cg_rgb_stroke, (int id, double r, double g, double b, double a), {
  var o = window._cgMap.get(id); if (!o) return;
  o.ctx.strokeStyle = 'rgba(' + Math.round(r*255) + ',' + Math.round(g*255) + ',' + Math.round(b*255) + ',' + a.toFixed(4) + ')';
});
EM_JS(void, js_cg_line_w, (int id, double w), { var o = window._cgMap.get(id); if (o) o.ctx.lineWidth = w; });
EM_JS(void, js_cg_line_cap, (int id), { var o = window._cgMap.get(id); if (o) o.ctx.lineCap = 'round'; });
EM_JS(void, js_cg_line_join, (int id), { var o = window._cgMap.get(id); if (o) o.ctx.lineJoin = 'round'; });
EM_JS(void, js_cg_blend_clear, (int id), { var o = window._cgMap.get(id); if (o) o.ctx.globalCompositeOperation = 'destination-out'; });
EM_JS(void, js_cg_save, (int id), { var o = window._cgMap.get(id); if (o) o.ctx.save(); });
EM_JS(void, js_cg_restore, (int id), { var o = window._cgMap.get(id); if (o) o.ctx.restore(); });
EM_JS(void, js_cg_translate, (int id, double x, double y), { var o = window._cgMap.get(id); if (o) o.ctx.translate(x, y); });
EM_JS(void, js_cg_scale, (int id, double x, double y), { var o = window._cgMap.get(id); if (o) o.ctx.scale(x, y); });
EM_JS(void, js_cg_rotate, (int id, double a), { var o = window._cgMap.get(id); if (o) o.ctx.rotate(a); });
EM_JS(void, js_cg_clip_rect, (int id, double x, double y, double w, double h), {
  var o = window._cgMap.get(id); if (!o) return;
  o.ctx.beginPath(); o.ctx.rect(x, y, w, h); o.ctx.clip(); o.pathOpen = false;
});
EM_JS(void, js_cg_fill_rect, (int id, double x, double y, double w, double h), {
  var o = window._cgMap.get(id); if (o) o.ctx.fillRect(x, y, w, h);
});
EM_JS(void, js_cg_clear_rect, (int id, double x, double y, double w, double h), {
  var o = window._cgMap.get(id); if (!o) return;
  if (o.gray) {
    o.ctx.save(); o.ctx.fillStyle = '#000'; o.ctx.fillRect(x, y, w, h); o.ctx.restore();
  } else {
    o.ctx.clearRect(x, y, w, h);
  }
});
EM_JS(void, js_cg_stroke_rect, (int id, double x, double y, double w, double h), {
  var o = window._cgMap.get(id); if (o) o.ctx.strokeRect(x, y, w, h);
});
EM_JS(void, js_cg_fill_ellipse, (int id, double x, double y, double w, double h), {
  var o = window._cgMap.get(id); if (!o) return;
  o.ctx.beginPath(); o.ctx.ellipse(x + w * 0.5, y + h * 0.5, Math.abs(w * 0.5), Math.abs(h * 0.5), 0, 0, Math.PI * 2); o.ctx.fill(); o.pathOpen = false;
});
EM_JS(void, js_cg_stroke_ellipse, (int id, double x, double y, double w, double h), {
  var o = window._cgMap.get(id); if (!o) return;
  o.ctx.beginPath(); o.ctx.ellipse(x + w * 0.5, y + h * 0.5, Math.abs(w * 0.5), Math.abs(h * 0.5), 0, 0, Math.PI * 2); o.ctx.stroke(); o.pathOpen = false;
});
EM_JS(void, js_cg_move_to, (int id, double x, double y), {
  var o = window._cgMap.get(id); if (!o) return;
  if (!o.pathOpen) { o.ctx.beginPath(); o.pathOpen = true; }
  o.ctx.moveTo(x, y);
});
EM_JS(void, js_cg_line_to, (int id, double x, double y), {
  var o = window._cgMap.get(id); if (!o) return;
  if (!o.pathOpen) { o.ctx.beginPath(); o.pathOpen = true; }
  o.ctx.lineTo(x, y);
});
EM_JS(void, js_cg_quad_to, (int id, double cpx, double cpy, double x, double y), {
  var o = window._cgMap.get(id); if (!o) return;
  if (!o.pathOpen) { o.ctx.beginPath(); o.pathOpen = true; }
  o.ctx.quadraticCurveTo(cpx, cpy, x, y);
});
EM_JS(void, js_cg_close_path, (int id), { var o = window._cgMap.get(id); if (o && o.pathOpen) o.ctx.closePath(); });
EM_JS(void, js_cg_fill_path, (int id), { var o = window._cgMap.get(id); if (o) { o.ctx.fill(); o.pathOpen = false; } });
EM_JS(void, js_cg_stroke_path, (int id), { var o = window._cgMap.get(id); if (o) { o.ctx.stroke(); o.pathOpen = false; } });

EM_JS(void, js_ct_measure, (const char *fontName, double size, const char *str, double *out5), {
  var ctx = window._cgMeas;
  ctx.font = window._cgFontCss(UTF8ToString(fontName), size);
  ctx.textBaseline = 'alphabetic';
  ctx.textAlign = 'left';
  var s = UTF8ToString(str);
  var m = ctx.measureText(s);
  var left = (m.actualBoundingBoxLeft !== undefined) ? m.actualBoundingBoxLeft : 0;
  var right = (m.actualBoundingBoxRight !== undefined) ? m.actualBoundingBoxRight : m.width;
  var asc = (m.actualBoundingBoxAscent !== undefined && m.actualBoundingBoxAscent > 0) ? m.actualBoundingBoxAscent : size * 0.74;
  var desc = (m.actualBoundingBoxDescent !== undefined) ? m.actualBoundingBoxDescent : size * 0.22;
  HEAPF64[(out5 >> 3) + 0] = m.width;
  HEAPF64[(out5 >> 3) + 1] = left;
  HEAPF64[(out5 >> 3) + 2] = right;
  HEAPF64[(out5 >> 3) + 3] = asc;
  HEAPF64[(out5 >> 3) + 4] = desc;
});

EM_JS(void, js_ct_draw, (int id, const char *fontName, double size, const char *str, double x, double y, int mode), {
  var o = window._cgMap.get(id); if (!o) return;
  var ctx = o.ctx;
  ctx.save();
  ctx.translate(x, y);
  ctx.scale(1, -1);
  ctx.font = window._cgFontCss(UTF8ToString(fontName), size);
  ctx.textBaseline = 'alphabetic';
  ctx.textAlign = 'left';
  var s = UTF8ToString(str);
  if (mode === 2) {
    ctx.strokeText(s, 0, 0);
    ctx.fillText(s, 0, 0);
  } else {
    ctx.fillText(s, 0, 0);
  }
  ctx.restore();
});

static inline void CFRelease(CFTypeRef p) {
  if (p) delete static_cast<const CFObj *>(p);
}
static inline CFStringRef CFStringCreateWithCString(void *, const char *s, int) { return new CFStringObj(s); }
static inline CFDictionaryRef CFDictionaryCreate(void *, const void **keys, const void **vals, int n, void *, void *) {
  auto *d = new CFDictObj();
  for (int i = 0; i < n; i++)
    if (keys[i] == kCTFontAttributeName) d->font = (CTFontRef)vals[i];
  return d;
}
static inline CFAttributedStringRef CFAttributedStringCreate(void *, CFStringRef s, CFDictionaryRef d) {
  auto *a = new CFAttributedStringObj();
  a->text = s ? s->s : "";
  a->font = d ? d->font : nullptr;
  return a;
}
static inline CTFontRef CTFontCreateWithName(CFStringRef name, double size, void *) {
  js_cg_init_env();
  auto *f = new CTFontObj();
  f->name = name ? name->s : "Helvetica-Bold";
  f->size = size;
  double m[5] = {};
  js_ct_measure(f->name.c_str(), size, "H", m);
  f->capH = m[3] > 1.0 ? m[3] : size * 0.72;
  return f;
}
static inline double CTFontGetCapHeight(CTFontRef f) { return f ? f->capH : 12.0; }
static inline bool CTFontGetGlyphsForCharacters(CTFontRef, const UniChar *u, CGGlyph *g, int n) {
  for (int i = 0; i < n; i++) g[i] = u[i];
  return true;
}
static inline void CTFontGetBoundingRectsForGlyphs(CTFontRef f, int, const CGGlyph *g, CGRect *r, int n) {
  for (int i = 0; i < n; i++) {
    char s[2] = {(char)(g[i] & 127), 0};
    double m[5] = {};
    js_ct_measure(f->name.c_str(), f->size, s, m);
    double w = std::max(1.0, m[1] + m[2] + 2.0);
    double h = std::max(1.0, m[3] + m[4] + 2.0);
    r[i] = CGRectMake(-m[1] - 1.0, -m[4] - 1.0, w, h);
  }
}
static inline void CTFontGetAdvancesForGlyphs(CTFontRef f, int, const CGGlyph *g, CGSize *ad, int n) {
  for (int i = 0; i < n; i++) {
    char s[2] = {(char)(g[i] & 127), 0};
    double m[5] = {};
    js_ct_measure(f->name.c_str(), f->size, s, m);
    ad[i] = {m[0], 0};
  }
}
static inline void CTFontDrawGlyphs(CTFontRef f, const CGGlyph *g, const CGPoint *p, int n, CGContextRef ctx) {
  if (!f || !ctx) return;
  for (int i = 0; i < n; i++) {
    char s[2] = {(char)(g[i] & 127), 0};
    js_ct_draw(ctx->jsId, f->name.c_str(), f->size, s, p[i].x, p[i].y, kCGTextFill);
  }
}
static inline CTLineRef CTLineCreateWithAttributedString(CFAttributedStringRef a) {
  auto *l = new CTLineObj();
  if (a) {
    l->text = a->text;
    l->font = a->font;
  }
  return l;
}
static inline double CTLineGetTypographicBounds(CTLineRef l, void *, void *, void *) {
  if (!l || !l->font) return 0;
  double m[5] = {};
  js_ct_measure(l->font->name.c_str(), l->font->size, l->text.c_str(), m);
  return m[0];
}
static inline void CTLineDraw(CTLineRef l, CGContextRef ctx) {
  if (!l || !l->font || !ctx) return;
  js_ct_draw(ctx->jsId, l->font->name.c_str(), l->font->size, l->text.c_str(), ctx->tx, ctx->ty, ctx->textMode);
}

static inline CGColorSpaceRef CGColorSpaceCreateDeviceRGB() { return new CGColorSpaceObj(false); }
static inline CGColorSpaceRef CGColorSpaceCreateDeviceGray() { return new CGColorSpaceObj(true); }
static inline void CGColorSpaceRelease(CGColorSpaceRef cs) { delete cs; }

static inline CGContextRef CGBitmapContextCreate(void *data, size_t w, size_t h, size_t, size_t bpr, CGColorSpaceRef cs, uint32_t) {
  js_cg_init_env();
  auto *c = new CGContextObj();
  c->data = (uint8_t *)data;
  c->w = (int)w;
  c->h = (int)h;
  c->bpr = (int)bpr;
  c->gray = cs ? cs->gray : false;
  c->jsId = js_cg_create(c->w, c->h, c->gray ? 1 : 0);
  return c;
}
static inline void wasmCgSync(CGContextRef g) {
  if (g && g->data && g->jsId) js_cg_sync(g->jsId, g->data, g->w, g->h, g->bpr, g->gray ? 1 : 0);
}
static inline void CGContextRelease(CGContextRef g) {
  if (!g) return;
  wasmCgSync(g);
  js_cg_release(g->jsId);
  delete g;
}

static inline void CGContextSetRGBFillColor(CGContextRef g, double r, double gr, double b, double a) { js_cg_rgb_fill(g->jsId, r, gr, b, a); }
static inline void CGContextSetRGBStrokeColor(CGContextRef g, double r, double gr, double b, double a) { js_cg_rgb_stroke(g->jsId, r, gr, b, a); }
static inline void CGContextSetGrayFillColor(CGContextRef g, double v, double a) { js_cg_rgb_fill(g->jsId, v, v, v, a); }
static inline void CGContextSetLineWidth(CGContextRef g, double w) { js_cg_line_w(g->jsId, w); }
static inline void CGContextSetLineCap(CGContextRef g, int) { js_cg_line_cap(g->jsId); }
static inline void CGContextSetLineJoin(CGContextRef g, int) { js_cg_line_join(g->jsId); }
static inline void CGContextSetBlendMode(CGContextRef g, int m) {
  if (m == kCGBlendModeClear) js_cg_blend_clear(g->jsId);
}
static inline void CGContextSaveGState(CGContextRef g) { js_cg_save(g->jsId); }
static inline void CGContextRestoreGState(CGContextRef g) { js_cg_restore(g->jsId); }
static inline void CGContextTranslateCTM(CGContextRef g, double x, double y) { js_cg_translate(g->jsId, x, y); }
static inline void CGContextScaleCTM(CGContextRef g, double x, double y) { js_cg_scale(g->jsId, x, y); }
static inline void CGContextRotateCTM(CGContextRef g, double a) { js_cg_rotate(g->jsId, a); }
static inline void CGContextClipToRect(CGContextRef g, CGRect r) { js_cg_clip_rect(g->jsId, r.origin.x, r.origin.y, r.size.width, r.size.height); }
static inline void CGContextFillRect(CGContextRef g, CGRect r) { js_cg_fill_rect(g->jsId, r.origin.x, r.origin.y, r.size.width, r.size.height); }
static inline void CGContextClearRect(CGContextRef g, CGRect r) { js_cg_clear_rect(g->jsId, r.origin.x, r.origin.y, r.size.width, r.size.height); }
static inline void CGContextStrokeRect(CGContextRef g, CGRect r) { js_cg_stroke_rect(g->jsId, r.origin.x, r.origin.y, r.size.width, r.size.height); }
static inline void CGContextFillEllipseInRect(CGContextRef g, CGRect r) {
  js_cg_fill_ellipse(g->jsId, r.origin.x, r.origin.y, r.size.width, r.size.height);
}
static inline void CGContextStrokeEllipseInRect(CGContextRef g, CGRect r) {
  js_cg_stroke_ellipse(g->jsId, r.origin.x, r.origin.y, r.size.width, r.size.height);
}
static inline void CGContextMoveToPoint(CGContextRef g, double x, double y) { js_cg_move_to(g->jsId, x, y); }
static inline void CGContextAddLineToPoint(CGContextRef g, double x, double y) { js_cg_line_to(g->jsId, x, y); }
static inline void CGContextAddQuadCurveToPoint(CGContextRef g, double cpx, double cpy, double x, double y) {
  js_cg_quad_to(g->jsId, cpx, cpy, x, y);
}
static inline void CGContextClosePath(CGContextRef g) { js_cg_close_path(g->jsId); }
static inline void CGContextFillPath(CGContextRef g) { js_cg_fill_path(g->jsId); }
static inline void CGContextStrokePath(CGContextRef g) { js_cg_stroke_path(g->jsId); }
static inline void CGContextSetTextMatrix(CGContextRef, CGAffineTransform) {}
static inline void CGContextSetTextDrawingMode(CGContextRef g, int m) { g->textMode = m; }
static inline void CGContextSetTextPosition(CGContextRef g, double x, double y) {
  g->tx = x;
  g->ty = y;
}

// LocalStorage save bridge
EM_JS(void, js_save_write, (const char *txt), {
  try { localStorage.setItem('gridlock02_save_v1', UTF8ToString(txt)); } catch (e) {}
});
EM_JS(char *, js_save_read, (), {
  try {
    var s = localStorage.getItem('gridlock02_save_v1');
    if (!s) return 0;
    var n = s.length * 4 + 1;  // enough for any UTF-8; lengthBytesUTF8 is left out of some builds
    var p = _malloc(n);
    stringToUTF8(s, p, n);
    return p;
  } catch (e) { return 0; }
});

// Loading progress & status callback into the web shell
EM_JS(void, js_on_load_progress, (float pct, const char *label), {
  if (window.onGridlockLoad) window.onGridlockLoad(pct, UTF8ToString(label));
});

#endif
