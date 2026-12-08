# DFA diagram

Hand-drawn diagram of the deterministic finite automaton used by the lexer.

| File | Contents |
|---|---|
| [dfa1.jpeg](dfa1.jpeg) | whitespace, comments, identifiers, numbers, char and string constants |
| [dfa2.jpeg](dfa2.jpeg) | operators, separators, error table |

## Legend

| Symbol | Meaning |
|---|---|
| `(F)` | final state: a token can end here |
| `(n)` | non-final state |
| `↺ x` | loop: reading `x` keeps the automaton in the same state |
| `␣` | **underscore `_`** (see the correction below) |

> **Correction:** in `dfa1.jpeg` the legend says `␣ = space`. It should say
> `␣ = underscore (_)`. Identifiers start with a letter or `_` and continue
> with letters, digits or `_`:
>
> ```
> START ─ letter/_ ─► Identifier (F) ↺ letter/digit/_
> ```
>
> A space never belongs to an identifier: it leads to the `Whitespace` state.

## States

The states in the diagram have the same names as the `State` enum in
[`include/lexer.h`](../include/lexer.h).
