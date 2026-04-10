# Fractal Tree in C

A recursive fractal tree renderer in pure C. No external libraries. Outputs a `.ppm` image.

![Fractial tree][tree.png]
---

## Build & Run

```bash
gcc main.c -lm -o main && ./main
```

Opens `tree.ppm` in any image viewer.

---

## The Math

### Branch Endpoint
Each branch starts at `(x, y)` and ends at `(x2, y2)`. Given an angle and a length:

```
x2 = x + cos(angle) × len
y2 = y − sin(angle) × len
```

The minus on `y2` exists because screen coordinates grow downward, opposite to standard math.

### Recursion
Every branch spawns two children from its tip, rotated ±0.4 radians and scaled by 0.7:

```
tree(tip, angle + 0.4, len × 0.7, depth − 1)
tree(tip, angle − 0.4, len × 0.7, depth − 1)
```

Total branches at depth `n`: `2ⁿ − 1`

### Convergence
Branch lengths form a geometric series. The tree always terminates because `0.7 < 1`:

```
len + 0.7·len + 0.7²·len + ... = len / (1 − 0.7) = 3.33·len
```

### Bresenham's Line Algorithm
Draws a line between two integer points using only addition and comparison — no floats, no division. An error term `err = dx − dy` tracks drift from the true line and corrects one pixel at a time.

---

## Parameters

| Parameter | Default | Effect |
|---|---|---|
| `max_depth` | `12` | Levels of recursion |
| `len` | `150` | Trunk length in pixels |
| `± 0.4` | radians | Branch spread angle (~23°) |
| `× 0.7` | ratio | How fast branches shrink |

---

## Output Format

PPM is a plain text header followed by raw RGB bytes:

```
P6
900 600
255
[R G B R G B ...]
```

`fwrite` dumps the pixel array directly — 900 × 600 × 3 = 1,620,000 bytes, no encoding.