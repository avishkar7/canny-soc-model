"""Local stand-in for ~eecs222/bin/CannyCalibration (Linux-only binary).

Sliders use the same semantics as the course canny.cpp (Heath et al.):
  sigma : Gaussian blur std-dev
  tlow  : low threshold as fraction of the high threshold
  thigh : fraction of non-max-suppressed candidate pixels that are NOT edges
Keys: s = print current values, q/Esc = quit (prints final values).
"""
import sys
import cv2
import numpy as np

path = sys.argv[1]
img = cv2.imread(path, cv2.IMREAD_GRAYSCALE)
if img is None:
    sys.exit(f"cannot read {path}")

DISPLAY_W = 1100
scale = DISPLAY_W / img.shape[1]
WIN = "Canny calibration (sigma / tlow / thigh)"

state = {"sigma": 60, "tlow": 30, "thigh": 80}  # slider units: x100


def heath_canny(sigma, tlow, thigh):
    blur = cv2.GaussianBlur(img, (0, 0), sigma) if sigma > 0 else img
    gx = cv2.Sobel(blur, cv2.CV_32F, 1, 0, ksize=3)
    gy = cv2.Sobel(blur, cv2.CV_32F, 0, 1, ksize=3)
    mag = cv2.magnitude(gx, gy)
    # NMS candidates: Canny with zero thresholds keeps every local max
    cand = cv2.Canny(blur, 0, 0, L2gradient=True) > 0
    vals = mag[cand]
    if vals.size == 0:
        return blur, np.zeros_like(img)
    high = float(np.percentile(vals, thigh * 100))
    low = tlow * high
    edges = cv2.Canny(blur, low, max(high, low + 1e-3), L2gradient=True)
    return blur, edges


def render(_=None):
    s = max(state["sigma"], 1) / 100
    tl = state["tlow"] / 100
    th = min(state["thigh"], 99) / 100
    blur, edges = heath_canny(s, tl, th)
    # Heath output: edges black on white
    out = 255 - edges
    small = lambda m: cv2.resize(m, None, fx=scale, fy=scale, interpolation=cv2.INTER_AREA)
    cv2.imshow("Original", small(img))
    cv2.imshow("Blurred", small(blur))
    cv2.imshow(WIN, small(out))
    render.last = (s, tl, th, out)


def make_cb(key):
    def cb(v):
        state[key] = v
        render()
    return cb


cv2.namedWindow(WIN)
cv2.createTrackbar("sigma x100", WIN, state["sigma"], 300, make_cb("sigma"))
cv2.createTrackbar("tlow x100", WIN, state["tlow"], 100, make_cb("tlow"))
cv2.createTrackbar("thigh x100", WIN, state["thigh"], 99, make_cb("thigh"))
render()

while True:
    k = cv2.waitKey(50) & 0xFF
    s, tl, th, out = render.last
    if k == ord("s"):
        print(f"sigma={s:.2f} tlow={tl:.2f} thigh={th:.2f}", flush=True)
    if k in (ord("q"), 27):
        break
    if cv2.getWindowProperty(WIN, cv2.WND_PROP_VISIBLE) < 1:
        break

s, tl, th, out = render.last
print(f"FINAL sigma={s:.2f} tlow={tl:.2f} thigh={th:.2f}", flush=True)
cv2.destroyAllWindows()
