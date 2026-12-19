# HW5 Test Bench Architecture

Target structure of the SystemC test bench in `canny.cpp`, taken from the
module visualization. This covers modules, ports, channels and bindings only.
The Canny algorithm and the image read/write logic are out of scope here.

## Hierarchy

```
Top top
├── sc_fifo<IMAGE> q1   (depth 1)
├── sc_fifo<IMAGE> q2   (depth 1)
├── Stimulus stimulus          [SC_THREAD main]
├── Platform platform          [no thread, structure only]
│   ├── sc_fifo<IMAGE> q1   (depth 1)
│   ├── sc_fifo<IMAGE> q2   (depth 1)
│   ├── DataIn  din            [SC_THREAD main]
│   ├── DUT     canny          [SC_THREAD main]
│   └── DataOut dout           [SC_THREAD main]
└── Monitor monitor            [SC_THREAD main]
```

## Data flow

```
stimulus.ImgOut ─► top.q1 ─► platform.ImgIn ─► din.ImgIn
                                               din.ImgOut   ─► platform.q1 ─► canny.ImgIn
                                               canny.ImgOut ─► platform.q2 ─► dout.ImgIn
                                               dout.ImgOut  ─► platform.ImgOut ─► top.q2 ─► monitor.ImgIn
```

Every port carries one `IMAGE` (the `Image_s` struct, `ROWS*COLS` bytes) per
transaction. Every channel is an `sc_fifo<IMAGE>` of depth 1, so each stage
blocks until the next stage has taken the previous frame.

## Modules and ports

### `Top` (instance `top`)

Top-level container. No ports, no thread.

| Member | Type | Purpose |
|---|---|---|
| `q1` | `sc_fifo<IMAGE>` (1) | Stimulus → Platform |
| `q2` | `sc_fifo<IMAGE>` (1) | Platform → Monitor |
| `stimulus` | `Stimulus` | Frame source |
| `platform` | `Platform` | Design under test plus its I/O adapters |
| `monitor` | `Monitor` | Frame sink |

Bindings:

| Port | Bound to |
|---|---|
| `stimulus.ImgOut` | `q1` |
| `platform.ImgIn` | `q1` |
| `platform.ImgOut` | `q2` |
| `monitor.ImgIn` | `q2` |

### `Stimulus` (instance `stimulus`)

Leaf module. Produces input frames.

| Port | Type | Takes / gives | Connects to |
|---|---|---|---|
| `ImgOut` | `sc_fifo_out<IMAGE>` | Writes one input frame per iteration | `top.q1` |

### `Platform` (instance `platform`)

Hierarchical module. No thread of its own. Wraps the DUT with an input and an
output adapter.

| Port | Type | Takes / gives | Connects to (outside) | Connects to (inside) |
|---|---|---|---|---|
| `ImgIn` | `sc_fifo_in<IMAGE>` | Input frame from the test bench | `top.q1` | `din.ImgIn` (port-to-port) |
| `ImgOut` | `sc_fifo_out<IMAGE>` | Edge frame back to the test bench | `top.q2` | `dout.ImgOut` (port-to-port) |

Internal channels and bindings:

| Member | Type | Writer | Reader |
|---|---|---|---|
| `q1` | `sc_fifo<IMAGE>` (1) | `din.ImgOut` | `canny.ImgIn` |
| `q2` | `sc_fifo<IMAGE>` (1) | `canny.ImgOut` | `dout.ImgIn` |

### `DataIn` (instance `din`)

Leaf module. Moves frames from the platform boundary to the DUT.

| Port | Type | Takes / gives | Connects to |
|---|---|---|---|
| `ImgIn` | `sc_fifo_in<IMAGE>` | Reads input frame | `platform.ImgIn` |
| `ImgOut` | `sc_fifo_out<IMAGE>` | Writes same frame | `platform.q1` |

### `DUT` (instance `canny`)

Leaf module. Runs edge detection.

| Port | Type | Takes / gives | Connects to |
|---|---|---|---|
| `ImgIn` | `sc_fifo_in<IMAGE>` | Reads input frame | `platform.q1` |
| `ImgOut` | `sc_fifo_out<IMAGE>` | Writes edge frame | `platform.q2` |

### `DataOut` (instance `dout`)

Leaf module. Moves frames from the DUT to the platform boundary.

| Port | Type | Takes / gives | Connects to |
|---|---|---|---|
| `ImgIn` | `sc_fifo_in<IMAGE>` | Reads edge frame | `platform.q2` |
| `ImgOut` | `sc_fifo_out<IMAGE>` | Writes same frame | `platform.ImgOut` |

### `Monitor` (instance `monitor`)

Leaf module. Consumes edge frames.

| Port | Type | Takes / gives | Connects to |
|---|---|---|---|
| `ImgIn` | `sc_fifo_in<IMAGE>` | Reads one edge frame per iteration | `top.q2` |

## Channel summary

Each `sc_fifo` must have exactly one writer and one reader.

| Channel | Writer | Reader |
|---|---|---|
| `top.q1` | `stimulus.ImgOut` | `platform.ImgIn` → `din.ImgIn` |
| `top.platform.q1` | `din.ImgOut` | `canny.ImgIn` |
| `top.platform.q2` | `canny.ImgOut` | `dout.ImgIn` |
| `top.q2` | `platform.ImgOut` ← `dout.ImgOut` | `monitor.ImgIn` |

---

## Corrections needed in current `canny.cpp`

Not applied yet. Line numbers refer to the current file. Limited to the test
bench structure; Canny and image-picking logic are not reviewed.

### Whole file

1. **Declaration order.** `Top` (line 65) is declared first but instantiates
   modules that are defined later. C++ needs full definitions before use.
   Order should be: `Stimulus`, `DataIn`, `DUT`, `DataOut`, `Platform`,
   `Monitor`, `Top`, `sc_main`.
2. **Nested function definitions.** `read_pgm_image` (inside `Stimulus::main`),
   `canny` (inside `DUT::main`) and `write_pgm_image` (inside `Monitor::main`)
   are defined inside other functions, which C++ does not allow. Move them to
   file scope (or make them member functions) and call them from `main`.
3. **Port naming.** Code uses `portTopOut`, `portStimOut`, `portPlatformIn`,
   `portPlatformOut`, `portMonitorIn`, `portDataInImgOut`, `portDutImgIn`,
   `portDutImgOut`, `portDataOutImgIn`, `portDataOutImgOut`, `portPlatform1`,
   `platformPort2`. None of these are declared. Use `ImgIn` / `ImgOut` on every
   module, per the diagram.
4. **Large locals on thread stacks.** An `IMAGE` is ~4 MB. Every thread that
   holds one as a local (`DataIn`, `DUT`, `DataOut`, plus `Stimulus` and
   `Monitor` which already do it) needs `set_stack_size(...)` in its
   constructor, or the image must be a module member instead of a local.

### `Top` (lines 65–77)

5. `sc_fifo<IMAGE> q1(1), q2(1);` is not valid in a class body. Declare
   `sc_fifo<IMAGE> q1, q2;` and initialise in the constructor list:
   `q1("q1", 1), q2("q2", 1)`.
6. Member types `Stim` and `Mon` do not exist. Use `Stimulus` and `Monitor`.
7. Instance names `stim1` / `mon1` differ from the diagram (`stimulus` /
   `monitor`). Rename to match the visualization.
8. Bindings should be `stimulus.ImgOut(q1)`, `platform.ImgIn(q1)`,
   `platform.ImgOut(q2)`, `monitor.ImgIn(q2)`.

### `Stimulus` (lines 80–154)

9. Contains a pasted copy of `Top`'s constructor (`SC_CTOR(Top)`, lines 85–91)
   and child members `Stim`, `Platform`, `Mon` (lines 82–84). Remove all of
   it. `Stimulus` is a leaf: one `sc_fifo_out<IMAGE> ImgOut`, one `main`
   thread, one `SC_CTOR(Stimulus)`.
10. `SC_CTOR(Stimulus)` (line 149) sits inside `main`'s braces. Brace
    structure around lines 146–154 is broken; constructor must be a direct
    member of the module.
11. Loop variable `i` is undeclared (line 94); line 147 (`i = image.`) is an
    incomplete statement.
12. `main` must end each iteration with `ImgOut.write(image);`.

### `Platform` (lines 156–172)

13. **No ports declared.** Add `sc_fifo_in<IMAGE> ImgIn;` and
    `sc_fifo_out<IMAGE> ImgOut;`.
14. Member types/names: `DUT dut` should be `DUT canny`; `din1` / `dout1`
    should be `din` / `dout` to match the diagram.
15. **Wrong bindings.** Current code binds `din`'s input to `q1` and `dout`'s
    output to `q2`. That gives `q1` two readers (`din`, `dut`) and `q2` two
    writers (`dut`, `dout`), which `sc_fifo` rejects at elaboration, and it
    leaves the platform ports unconnected. Correct bindings:
    - `din.ImgIn(ImgIn)` (port-to-port)
    - `din.ImgOut(q1)`
    - `canny.ImgIn(q1)`
    - `canny.ImgOut(q2)`
    - `dout.ImgIn(q2)`
    - `dout.ImgOut(ImgOut)` (port-to-port)
    The two "need to check" comments on lines 165 and 170 point at exactly
    this.

### `DataIn` (lines 174–191)

16. Body is a pasted copy of `Platform` with nonexistent types `Din`, `Canny`,
    `Dout`, undeclared signals `asig`/`bsig`, and its own `q1`/`q2`. Remove all
    of it. `DataIn` is a leaf: `sc_fifo_in<IMAGE> ImgIn`,
    `sc_fifo_out<IMAGE> ImgOut`, `SC_CTOR(DataIn)` with `SC_THREAD(main)`.
17. No `SC_THREAD(main)` registration, so `main` never runs.
18. `main` runs once and uses undeclared `imgIn`/`imgOut`. `sc_fifo::write`
    takes an argument and returns `void`, so `imgOut = q1.write();` is
    invalid. Should be an endless loop: read from `ImgIn` into a local
    `IMAGE`, write it to `ImgOut`.

### `DUT` (lines 193–671)

19. **No ports.** Add `sc_fifo_in<IMAGE> ImgIn;` and
    `sc_fifo_out<IMAGE> ImgOut;`.
20. **No constructor.** Add `SC_CTOR(DUT)` with `SC_THREAD(main)` and
    `set_stack_size(...)`.
21. `for(;;;)` (line 195) is a syntax error. Use `for(;;)`.
22. Loop body shape: `ImgIn.read(image)` → run edge detection into `edge` →
    `ImgOut.write(edge)`.

### `DataOut` (lines 673–690)

23. Same pasted `Platform` body as `DataIn`. Remove. Leaf with
    `sc_fifo_in<IMAGE> ImgIn`, `sc_fifo_out<IMAGE> ImgOut`,
    `SC_CTOR(DataOut)` with `SC_THREAD(main)`.
24. `main` reads `q2` (a member it should not have) and calls
    `platformPort2.write()` (undeclared, wrong signature). Should be an
    endless loop: `ImgIn.read(img); ImgOut.write(img);`.

### `Monitor` (lines 692–728)

25. Port `ImgIn` is correct.
26. Loop variable `i` undeclared (line 695).
27. Each iteration must `ImgIn.read(edge)` before writing the output file.

### Simulation end

28. `DataIn`, `DUT` and `DataOut` loop forever and block on empty FIFOs once
    `Stimulus` stops, so the simulation ends by starvation after `Monitor`
    finishes its `IMG_NUM` frames. That works without changes; calling
    `sc_stop()` at the end of `Monitor::main` is an optional, more explicit
    alternative.
