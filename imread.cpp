#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
    VideoCapture video("video.mp4");

    string chars = "@#S%?*+;:..";

    Mat frame;

    while (video.read(frame))
    {
        resize(frame, frame, Size(60, 30));

        system("cls");

        for (int i = 0; i < frame.rows; i++)
        {
            for (int j = 0; j < frame.cols; j++)
            {
                Vec3b pixel = frame.at<Vec3b>(i, j);

                int b = pixel[0];
                int g = pixel[1];
                int r = pixel[2];

                int brightness = (r + g + b) / 3;

                int index = brightness * chars.length() / 256;

                cout << chars[index];
            }

            cout << endl;
        }
    }

    return 0;
}