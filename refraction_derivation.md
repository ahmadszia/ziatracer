# Derivation of the Refraction Function

The following function computes the direction of a refracted ray:

```cpp
inline vec3 refract(const vec3& uv, const vec3& n, double etai_over_etat) {
    auto cos_theta = std::fmin(dot(-uv, n), 1.0);
    vec3 r_out_perp =  etai_over_etat * (uv + cos_theta*n);
    vec3 r_out_parallel = -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
    return r_out_perp + r_out_parallel;
}
```

It assumes that `uv` and `n` are unit vectors. `uv` points in the direction of the incoming ray, and `n` points from the refracting surface toward the incident medium.

## 1. Separate the incoming direction

Let `uv` be the incident unit direction and let `n` be the surface normal. Decompose `uv` into components perpendicular and parallel to the surface:

```text
uv = uv_perp + uv_parallel
```

The component parallel to `n` is:

```text
uv_parallel = dot(uv, n) * n
```

The component perpendicular to `n` is therefore:

```text
uv_perp = uv - dot(uv, n) * n
```

For rays arriving at the surface, `dot(uv, n)` is normally negative because `uv` points into the surface while `n` points back toward the incident medium. The code avoids a sign confusion by using `-uv`:

```cpp
auto cos_theta = std::fmin(dot(-uv, n), 1.0);
```

Because `uv` and `n` are unit vectors,

```text
dot(-uv, n) = cos(theta)
```

where `theta` is the angle between the incident ray direction and the normal on the incident side. Clamping the cosine to `1.0` protects against small floating-point errors that could otherwise make it slightly greater than 1.

## 2. Apply Snell's law

Snell's law relates the incident and transmitted angles:

```text
eta_i * sin(theta_i) = eta_t * sin(theta_t)
```

Rearranging it gives:

```text
sin(theta_t) = (eta_i / eta_t) * sin(theta_i)
```

The ratio `eta_i / eta_t` is passed to the function as `etai_over_etat`.

The component perpendicular to the normal is scaled by this ratio:

```text
r_out_perp = (eta_i / eta_t) * uv_perp
```

The code constructs `uv_perp` using the opposite sign:

```cpp
etai_over_etat * (uv + cos_theta*n)
```

This is equivalent to `uv - dot(uv, n) * n` because:

```text
cos(theta) = -dot(uv, n)
```

and therefore:

```text
uv + cos(theta) * n = uv - dot(uv, n) * n
```

Thus:

```text
r_out_perp = (eta_i / eta_t) * (uv + cos(theta) * n)
```

## 3. Recover the normal component

A refracted direction is expected to have unit length. If `r_out_perp` is the perpendicular component, the parallel-to-normal component must satisfy:

```text
|r_out_perp|^2 + |r_out_parallel|^2 = 1
```

Therefore:

```text
|r_out_parallel| = sqrt(1 - |r_out_perp|^2)
```

The refracted ray crosses through the surface, so this component points in the opposite direction from the normal used on the incident side:

```text
r_out_parallel = -sqrt(1 - |r_out_perp|^2) * n
```

This is implemented as:

```cpp
vec3 r_out_parallel =
    -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
```

`fabs` protects the subtraction from a tiny negative result caused by floating-point rounding.

## 4. Combine both components

Finally, the complete refracted direction is:

```text
r_out = r_out_perp + r_out_parallel
```

This corresponds directly to:

```cpp
return r_out_perp + r_out_parallel;
```

## Total internal reflection

The formula assumes refraction is possible. It may be called for an interface where no real refracted direction exists, in which case `|r_out_perp|^2` can exceed `1`.

A caller should first test for total internal reflection:

```cpp
bool cannot_refract =
    eta_ratio * sin_theta > 1.0;
```

where:

```cpp
double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);
```

If `cannot_refract` is true, the ray should be reflected instead. The refraction function itself does not perform that decision.

## Summary

The function:

1. Finds the cosine of the incident angle.
2. Builds the tangent/perpendicular incident component.
3. Scales that component by the refractive-index ratio.
4. Reconstructs the normal component to make the result unit length.
5. Combines the two components to produce the refracted direction.
