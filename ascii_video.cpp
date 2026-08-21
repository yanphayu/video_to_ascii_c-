#include <iostream>
#include <string>
#include <cstdlib>
#include <chrono>
#include <opencv2/opencv.hpp>
#include <windows.h>

using namespace std;
using namespace cv;

static void appendNum(string& s, int v)
{
    char t[4];
    int i = 0;
    do { t[i++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (i) s += t[--i];
}

int main(int argc, char** argv)
{
    mciSendString("open vdo2.mp3 alias m", NULL, 0, NULL);
    mciSendString("play m", NULL, 0, NULL);

    VideoCapture video(argc > 1 ? argv[1] : "vdo2.mp4");

    if (!video.isOpened())
    {
        cout << "Cannot open video!" << endl;
        return -1;
    }

    double fps = video.get(CAP_PROP_FPS);
    if (fps <= 0 || fps > 240) fps = 30;
    double frameTime = 1000.0 / fps;

    char fpsText[64];
    snprintf(fpsText, sizeof(fpsText), "%.2f fps", fps);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD mode;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    CONSOLE_CURSOR_INFO ci;
    GetConsoleCursorInfo(hOut, &ci);
    ci.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &ci);

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hOut, &csbi);
    int conW = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int conH = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    double vw = video.get(CAP_PROP_FRAME_WIDTH);
    double vh = video.get(CAP_PROP_FRAME_HEIGHT);
    if (vw <= 0 || vh <= 0) { vw = 640; vh = 360; }

    int maxW = conW - 1;
    int maxH = conH - 3;
    if (argc > 2 && atoi(argv[2]) > 0) maxW = min(maxW, atoi(argv[2]));
    int h = (int)min((double)maxH, maxW * vh / (2.0 * vw));
    if (h < 1) h = 1;
    int w = (int)min((double)maxW, 2.0 * h * vw / vh);
    if (w < 1) w = 1;

    const string ramp = " .:-=+*#%@";
    const int levels = (int)ramp.size() - 1;
    const int Q = 32;
    string buf;
    buf.reserve((size_t)(w + 1) * h * 20 + 64);

    Mat frame, gray, small;
    bool first = true;
    long long n = 0;
    auto t0 = chrono::steady_clock::now();

    while (video.read(frame))
    {
        resize(frame, small, Size(w, h), 0, 0, INTER_AREA);
        cvtColor(small, gray, COLOR_BGR2GRAY);

        buf.clear();
        int lr = -1, lg = -1, lb = -1;
        for (int i = 0; i < h; i++)
        {
            const uchar* grow = gray.ptr<uchar>(i);
            const Vec3b* crow = small.ptr<Vec3b>(i);
            for (int j = 0; j < w; j++)
            {
                char ch = ramp[grow[j] * levels / 255];
                if (ch == ' ') { buf += ' '; continue; }

                const Vec3b& px = crow[j];
                int b = px[0] & ~(Q - 1), g = px[1] & ~(Q - 1), r = px[2] & ~(Q - 1);
                if (r != lr || g != lg || b != lb)
                {
                    buf.append("\033[38;2;", 7);
                    appendNum(buf, r); buf += ';';
                    appendNum(buf, g); buf += ';';
                    appendNum(buf, b); buf += 'm';
                    lr = r; lg = g; lb = b;
                }
                buf += ch;
            }
            buf += '\n';
        }
        buf += "\033[0m\n";
        buf += fpsText;

        if (first) { system("cls"); first = false; }
        else       cout << "\033[H";

        cout.write(buf.data(), buf.size());
        cout.flush();

        n++;
        double target = n * frameTime;
        double elapsed = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (elapsed < target)
        {
            Sleep((DWORD)(target - elapsed));
        }
        else
        {
            long long skip = (long long)((elapsed - target) / frameTime);
            for (long long s = 0; s < skip && video.grab(); s++) n++;
        }

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            break;
    }

    ci.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &ci);

    mciSendString("close m", NULL, 0, NULL);

    return 0;
}
