# 11. A hit points at the shape's material

## Context

ADR 0009 says a shape holds a material, the hit carries that material, and shading is the material's job. A new way of shading, a mirror for example, would be a new material class, and the shapes would not change.

`Hit` stores a `Material` by value. A subclass copied into that member would be sliced to `Material`, and the new behaviour would be lost.

## Decision

Each shape owns its material with `std::unique_ptr<Material>`. `Hit` stores a `const Material*`, which points at the material the shape owns. The pointer stays valid while the shape is alive. `Material` has a virtual destructor. `Sphere`, `Plane` and `Triangle` still do not mention any particular material. `shade` stays a non-virtual method that applies Lambert's law.

## Status

Proposed

## Consequences

- A new material class can be stored in a shape and called through the hit.
- A hit must not be used after its shape has been destroyed.
- The existing shade tests still construct a `Material` on the stack and call `shade`, and they do not go through a hit.
