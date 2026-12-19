"""1:1 Python port of the reconstructed CannyCalibration.cpp (same OpenCV calls)."""
import sys
import cv2

src = cv2.imread(sys.argv[1], cv2.IMREAD_COLOR)
if src is None:
    sys.exit(-1)

state = {"min": 30, "max": 80, "kernel": 0}
W_IN, W_BLR, W_OUT, W_CTL = "Canny Input", "Canny Blurred", "Canny Output", "Canny Calibration"


def canny_threshold(_=None):
    for name, key in (("Min Threshold:", "min"), ("Max Threshold:", "max"), ("Kernel(3+k*2):", "kernel")):
        v = cv2.getTrackbarPos(name, W_CTL)
        if v >= 0:
            state[key] = v
    ks = 3 + state["kernel"] * 2
    src_blur = cv2.blur(src_gray, (ks, ks), anchor=(-1, -1), borderType=cv2.BORDER_DEFAULT)
    cv2.imshow(W_BLR, src_blur)
    edges = cv2.Canny(src_blur, state["min"], state["max"], apertureSize=ks, L2gradient=False)
    cv2.imshow(W_OUT, cv2.bitwise_not(edges))


h, w = src.shape[:2]
while w > 1024 or h > 1024:
    w //= 2
    h //= 2

cv2.namedWindow(W_IN, cv2.WINDOW_NORMAL)
cv2.resizeWindow(W_IN, w, h)
cv2.imshow(W_IN, src)
src_gray = cv2.cvtColor(src, cv2.COLOR_BGR2GRAY)
for win in (W_BLR, W_OUT):
    cv2.namedWindow(win, cv2.WINDOW_NORMAL)
    cv2.resizeWindow(win, w, h)
cv2.namedWindow(W_CTL, cv2.WINDOW_NORMAL)
cv2.resizeWindow(W_CTL, 500, 1)

cv2.createTrackbar("Min Threshold:", W_CTL, state["min"], 100, canny_threshold)
cv2.createTrackbar("Max Threshold:", W_CTL, state["max"], 300, canny_threshold)
cv2.createTrackbar("Kernel(3+k*2):", W_CTL, state["kernel"], 2, canny_threshold)

canny_threshold()
cv2.waitKey(0)
print(f"FINAL min={state['min']} max={state['max']} kernel_size={3 + state['kernel'] * 2}")
