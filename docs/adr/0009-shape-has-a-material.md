# 9. A shape has a material

## Context

A sphere and a plane are both surfaces a ray can meet, and each surface is made of something that decides its colour in the light. The colour is not a fact of the geometry.

One option was inheritance across the combination: a matte sphere, a matte plane, and a new class for every pairing of shape and material. With two shapes and two ways of shading, that is four classes, and it grows as a product.

## Decision

`Shape` is the interface for `hit`. `Sphere` and `Plane` implement it, and each one holds a `Material`. The hit carries that material. Shading is the material's job: `Material::shade` applies Lambert's law. It is not a method of the shape.

Adding a shape does not add a material, and adding a material does not add a shape.

## Status

Proposed

## Consequences

- The number of classes grows as shapes plus materials, not shapes times materials.
- `trace` asks a `Shape` for a hit, then asks the hit's material to shade. It never names `Sphere` or `Plane`.
- A shape cannot be built without a material, even when the test only cares about the hit point.
- `Material` is one class for now, beside `Shape`. A new way of shading, mirrors for example, would be a new material class, and the shapes would not change.
