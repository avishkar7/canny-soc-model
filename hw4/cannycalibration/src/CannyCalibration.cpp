// Reconstructed from ~eecs222/bin/CannyCalibration (x86-64 ELF, OpenCV 3.4,
// unstripped with DWARF). Globals, constants and call sequence match the
// disassembly of main() and CannyThreshold(int, void*).

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

using namespace cv;

Mat src, src_gray, src_blur, dst, detected_edges;

int minThreshold = 30;          // .data 0x6040d8
int maxThreshold = 80;          // .data 0x6040dc
int kernel = 0;                 // .bss  0x604304
int kernel_size;                // .bss  0x604300

const char *window_in  = "Canny Input";
const char *window_blr = "Canny Blurred";
const char *window_out = "Canny Output";
const char *window_ctl = "Canny Calibration";

static void CannyThreshold(int, void *)
{
    kernel_size = 3 + kernel * 2;                       // 3, 5 or 7

    // box filter (NOT Gaussian); same size as the Sobel aperture below
    blur(src_gray, src_blur, Size(kernel_size, kernel_size),
         Point(-1, -1), BORDER_DEFAULT);
    imshow(window_blr, src_blur);

    // absolute gradient thresholds, L1 gradient (L2gradient = false)
    Canny(src_blur, detected_edges, minThreshold, maxThreshold,
          kernel_size, false);

    bitwise_not(detected_edges, dst);                   // black edges on white
    imshow(window_out, dst);
}

int main(int argc, char **argv)
{
    src = imread(argv[1], IMREAD_COLOR);
    if (src.empty())
        return -1;

    int w = src.cols, h = src.rows;
    while (w > 1024 || h > 1024) {                      // shrink windows only
        w /= 2;
        h /= 2;
    }

    namedWindow(window_in, WINDOW_NORMAL);
    resizeWindow(window_in, w, h);
    imshow(window_in, src);

    cvtColor(src, src_gray, COLOR_BGR2GRAY);
    dst.create(src.size(), src.type());

    namedWindow(window_blr, WINDOW_NORMAL);
    resizeWindow(window_blr, w, h);
    namedWindow(window_out, WINDOW_NORMAL);
    resizeWindow(window_out, w, h);
    namedWindow(window_ctl, WINDOW_NORMAL);
    resizeWindow(window_ctl, 500, 1);

    createTrackbar("Min Threshold:", window_ctl, &minThreshold, 100, CannyThreshold);
    createTrackbar("Max Threshold:", window_ctl, &maxThreshold, 300, CannyThreshold);
    createTrackbar("Kernel(3+k*2):", window_ctl, &kernel, 2, CannyThreshold);

    CannyThreshold(0, 0);
    waitKey(0);
    return 0;
}
