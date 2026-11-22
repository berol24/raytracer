# 8. X to the right, Y up, Z forward

## Context

A single ray does not care which way the axes point. It starts to matter when a pixel column and a pixel row become an x and a y on the screen.

Two conventions are in common use. Ours puts the eye on the negative z side of a screen at z = 0, so the camera looks toward positive z. [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html) looks along negative z instead, which keeps a right-handed system.

## Decision

World axes are x to the right, y up, and z forward, away from the eye. Pixel columns count from the left and rows from the top. `Camera::rayThroughPixel` turns a row into an upward y by negating `(row + 0.5) - height / 2`, and the ray goes from the eye to that point on the screen.

## Status

Proposed

## Consequences

- The top row of the image is the top of the picture, and a sphere above the horizon appears in the upper rows.
- With y up and z pointing away from the eye, the system is left-handed. A formula copied from a right-handed text that looks along −z will come out mirrored or upside down.
- Columns and rows stay image coordinates. x and y stay world coordinates. The two pairs of names do not get mixed.
