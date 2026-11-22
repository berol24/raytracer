# 6. Colour is its own class

## Context

A colour is three numbers, and so is a vector. The open question from the domain model was whether adding two colours means the same thing as adding two directions.

`Vector` is a position or a direction. It supports addition, subtraction, scaling, dot product, length and normalisation. A pixel colour does not have a length, and normalising it would not mean anything.

## Decision

`Colour` is a class of its own, in `src/colour/`. It stores `_r`, `_g` and `_b`. It is not a `Vector`.

## Status

Proposed

## Consequences

- A function that takes a `Colour` cannot be handed a direction by mistake.
- Nothing in `Colour` checks that the components stay between 0 and 1. Lights will add colours past 1, and we have not decided whether to clamp them or to refuse them.
