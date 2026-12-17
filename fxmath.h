#ifndef FXMATH_H
#define FXMATH_H

typedef int16_t Fx16;

#define FX0 (0x0)
#define FX1 (0x0100)
#define FXHALF (0x0080)

static inline constexpr Fx16 mul(Fx16 a, Fx16 b)
{
  return (Fx16)((((int32_t)a * (int32_t)b) >> 8) & 0xffff);
}

static inline constexpr Fx16 dv(Fx16 a, Fx16 b)
{
  return (Fx16)(((((int32_t)a << 8) / (int32_t)b) >> 8) & 0xffff);
}

static inline constexpr Fx16 fx(int16_t whole = 0, uint16_t frac = 0)
{
  return whole >= 0 ? (whole << 8) | (frac & 0xff) : -((-whole << 8) | (frac & 0xff));
}

static inline constexpr int16_t i(Fx16 x)
{
  return (x < 0 ? -(-x >> 8) : x >> 8) & 0xffff;
}

static inline constexpr Fx16 clamp(Fx16 x, Fx16 low, Fx16 high)
{
  return min(max(x, low), high);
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

static inline constexpr Vec2 operator+(Vec2 a, Vec2 b) { return (Vec2){ a.x + b.x, a.y + b.y }; }
static inline constexpr Vec2 operator-(Vec2 a, Vec2 b) { return (Vec2){ a.x - b.x, a.y - b.y }; }
static inline constexpr Vec2 operator*(Vec2 a, Vec2 b) { return (Vec2){ mul(a.x, b.x), mul(a.y, b.y) }; }
static inline constexpr Vec2 operator*(Vec2 a, Fx16 b) { return (Vec2){ mul(a.x, b), mul(a.y, b) }; }
static inline constexpr Vec2 operator*(Fx16 a, Vec2 b) { return (Vec2){ mul(a, b.x), mul(a, b.y) }; }
static inline constexpr Vec2 operator/(Vec2 a, Vec2 b) { return (Vec2){ dv(a.x, b.x), dv(a.y, b.y) }; }
static inline constexpr Vec2 operator/(Vec2 a, Fx16 b) { return (Vec2){ dv(a.x, b), dv(a.y, b) }; }

#endif