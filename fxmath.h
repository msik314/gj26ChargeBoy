#ifndef FXMATH_H
#define FXMATH_H

typedef int16_t Fx16;

static inline Fx16 mul(Fx16 a, Fx16 b)
{
  int32_t res = (int32_t)a * (int32_t)b;
  return (Fx16)((res >> 8) & 0xffff);
}

static inline Fx16 dv(Fx16 a, Fx16 b)
{
  int32_t res = ((int32_t)a << 8) / (int32_t)b;
  return (Fx16)((res >> 8) & 0xffff);
}

static inline Fx16 fx(int16_t whole = 0, uint16_t frac = 0)
{
  return whole >= 0 ? (whole << 8) | (frac & 0xff) : -((-whole << 8) | (frac & 0xff));
}

static inline int16_t i(Fx16 x)
{
  return (x < 0 ? -(-x >> 8) : x >> 8) & 0xffff;
}

struct Vec2
{
  Fx16 x;
  Fx16 y;

  inline void operator+=(Vec2 b){ x += b.x; y += b.y; }
  inline void operator-=(Vec2 b){ x -= b.x; y = b.y; }
  inline void operator*=(Vec2 b){ x = mul(x, b.x); y = mul(y, b.y); }
  inline void operator*=(Fx16 b){ x = mul(x, b); y = mul(y, b); }
  inline void operator/=(Vec2 b){ x = dv(x, b.x); y = dv(y, b.y); }
  inline void operator/=(Fx16 b){ x = dv(x, b); y = dv(y, b); }
};

static inline Vec2 operator+(Vec2 a, Vec2 b) { return (Vec2){ a.x + b.x, a.y + b.y }; }
static inline Vec2 operator-(Vec2 a, Vec2 b) { return (Vec2){ a.x - b.x, a.y - b.y }; }
static inline Vec2 operator*(Vec2 a, Vec2 b) { return (Vec2){ mul(a.x, b.x), mul(a.y, b.y) }; }
static inline Vec2 operator*(Vec2 a, Fx16 b) { return (Vec2){ mul(a.x, b), mul(a.y, b) }; }
static inline Vec2 operator*(Fx16 a, Vec2 b) { return (Vec2){ mul(a, b.x), mul(a, b.y) }; }
static inline Vec2 operator/(Vec2 a, Vec2 b) { return (Vec2){ dv(a.x, b.x), dv(a.y, b.y) }; }
static inline Vec2 operator/(Vec2 a, Fx16 b) { return (Vec2){ dv(a.x, b), dv(a.y, b) }; }

#endif