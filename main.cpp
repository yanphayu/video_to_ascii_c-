#include <opencv2/opencv.hpp>
using namespace cv;
using namespace std;

int main(int argc, char** argv)
{
    VideoCapture video(argc > 1 ? argv[1] : "vdo.mp4");

    if (!video.isOpened())
    {
        cout << "Cannot open video!" << endl;
        return -1;
    }

    Mat frame;

    while (true)
    {
        video >> frame;

        if (frame.empty())
            break;

        imshow("Video", frame);

        if (waitKey(30) == 27) // ESC
            break;
    }

    video.release();
    destroyAllWindows();

    return 0;
}