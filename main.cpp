#include <iostream>
#include <chrono>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/component.hpp>

using namespace ftxui;

//? Settings
auto programDuration = std::chrono::seconds(4);
auto numberIncrement = 1;
auto screenRefreshRate = 1;

auto firstScreenRender = true;
auto lastScreenRenderTime = std::chrono::system_clock::now();
ftxui::Screen lastFrameScreen = ftxui::Screen::Create(ftxui::Dimension::Full(), ftxui::Dimension::Full());

auto screenRefreshInterval = std::chrono::duration<float>(1.0f / screenRefreshRate);
auto lastFrameTime = std::chrono::system_clock::now();
std::chrono::duration<float> programTime = std::chrono::duration<float>(0.0f);
auto currentNumber = 0;

class rootFinder {
    public:
        bool hasBeenCompleted = false;
        bool isInProgress = false;
        float timeToCompletion = 0;
        int highestNumber = 0;
        float averageTimePerRoot = 0;
};

rootFinder rootFinderOne;
rootFinder rootFinderTwo;
rootFinder rootFinderThree;

std::list<rootFinder*> rootFinders = {&rootFinderOne, &rootFinderTwo, &rootFinderThree};



void printAsciiTitle(){
    std::cout << R"(
    :::::::..       ...         ...   ::::::::::::.,:::::: :::::::..
    ;;;;``;;;;   .;;;;;;;.   .;;;;;;;.;;;;;;;;'''';;;;'''' ;;;;``;;;;
     [[[,/[[['  ,[[     \[[,,[[     \[[,   [[      [[cccc   [[[,/[[['
     $$$$$$c    $$$,     $$$$$$,     $$$   $$      $$""""   $$$$$$c
     888b "88bo,"888,_ _,88P"888,_ _,88P   88,     888oo,__ 888b "88bo,
     MMMM   "W"   "YMMMMMP"   "YMMMMMP"    MMM     """"YUMMMMMMM   "W"
    )" << std::endl;
}

/*void printProgressBar(){
    int barWidth = 50;
    float progress = programTime.count() / programDuration.count();
    std::cout << "[";
    int pos = barWidth * progress;
    for (int i = 0; i < barWidth; ++i) {
        if (i <= pos) std::cout << "#";
        else std::cout << "=";
    }
    std::cout << "]\r";
    std::cout.flush();
}*/



float getRootOne(float x) {
    return sqrt(x);
}

void runRootFinderOne(){
    auto startTime = std::chrono::system_clock::now();
    for (int i = 0; i < 100000000; i++){
        getRootOne(float(i));
    }
    auto endTime = std::chrono::system_clock::now();
    rootFinderOne.timeToCompletion = std::chrono::duration<float>(endTime - startTime).count();
}

int getRootTwo(int x){
    int currentRoot = 0;
    while (true){
        if (currentRoot * currentRoot > x) {
            return currentRoot;
        }
        currentRoot++;
    }
}

void runRootFinderTwo(){
    auto startTime = std::chrono::system_clock::now();
    for (int i = 0; i < 100000000; i++){
        getRootTwo(i);
    }
    auto endTime = std::chrono::system_clock::now();
    rootFinderTwo.timeToCompletion = std::chrono::duration<float>(endTime - startTime).count();
}

float getRootThree(float x){
    float million = 0;
    float hunderdThousand = 0;
    float tenThousand = 0;
    float thousand = 0;
    float hundred = 0;
    float ten = 0;
    float one = 0;
    float decimalOne = 0;
    float decimalTwo = 0;
    float decimalThree = 0;

    while(true){
        if (million * 1000000.0f * million * 1000000.0f > x){
            million --;
            million *= 1000000.0f;
            break;
        }
        million ++;
    }
    while(true){
        if ((million + hunderdThousand * 100000.0f) * (million + hunderdThousand * 100000.0f) > x){
            hunderdThousand --;
            hunderdThousand *= 100000.0f;
            break;
        }
        hunderdThousand ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand * 10000.0f) * (million + hunderdThousand + tenThousand * 10000.0f) > x){
            tenThousand --;
            tenThousand *= 10000.0f;
            break;
        }
        tenThousand ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand * 1000.0f) * (million + hunderdThousand + tenThousand + thousand * 1000.0f) > x){
            thousand --;
            thousand *= 1000.0f;
            break;
        }
        thousand ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred * 100.0f) * (million + hunderdThousand + tenThousand + thousand + hundred * 100.0f) > x){
            hundred --;
            hundred *= 100.0f;
            break;
        }
        hundred ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten * 10.0f) * (million + hunderdThousand + tenThousand + thousand + hundred + ten * 10.0f) > x){
            ten --;
            ten *= 10.0f;
            break;
        }
        ten ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten + one) * (million + hunderdThousand + tenThousand + thousand + hundred + ten + one) > x){
            one --;
            break;
        }
        one ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne * 0.1f) * (million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne * 0.1f) > x){
            decimalOne --;
            decimalOne *= 0.1f;
            break;
        }
        decimalOne ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo * 0.01f) * (million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo * 0.01f) > x){
            decimalTwo --;
            decimalTwo *= 0.01f;
            break;
        }
        decimalTwo ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo + decimalThree * 0.001f) * (million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo + decimalThree * 0.001f) > x){
            decimalThree --;
            decimalThree *= 0.001f;
            break;
        }
        decimalThree ++;
    }
    return million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo + decimalThree;
}

void runRootFinderThree(){
    auto startTime = std::chrono::system_clock::now();
    for (int i = 0; i < 100000000; i++){
        getRootThree(float(i));
    }
    auto endTime = std::chrono::system_clock::now();
    rootFinderThree.timeToCompletion = std::chrono::duration<float>(endTime - startTime).count();
}

float getRoots(float x){
    if (rootFinderOne.isInProgress){
        return getRootOne(x);
    } else if (rootFinderTwo.isInProgress){
        return float(getRootTwo(int(x)));
    } else if (rootFinderThree.isInProgress){
        return getRootThree(x);
    } else {
        return 0;
    }
}

void DoFTXUI(){
    auto screen = ftxui::ScreenInteractive::TerminalOutput();

    int count = 0;

    auto rootFinderOneButton = Button("RunRootFinder1", [&] {runRootFinderOne();});
    auto rootFinderTwoButton = Button("RunRootFinder2", [&] {runRootFinderTwo();});
    auto rootFinderThreeButton = Button("RunRootFinder3", [&] {runRootFinderThree();});
    auto exitButton = Button("Quit", screen.ExitLoopClosure());

    auto container = Container::Vertical({
        rootFinderOneButton->Render(),
        rootFinderTwoButton->Render(),
        rootFinderThreeButton->Render(),
        exitButton->Render(),
    });

    auto rootFinderOneBox = hbox({
        rootFinderOneButton->Render(),
        text("Time: " + std::to_string(rootFinderOne.timeToCompletion) + "s")
    });

    auto rootFinderTwoBox = hbox({
        rootFinderTwoButton->Render(),
        text("Time: " + std::to_string(rootFinderTwo.timeToCompletion) + "s")
    });

    auto rootFinderThreeBox = hbox({
        rootFinderThreeButton->Render(),
        text("Time: " + std::to_string(rootFinderThree.timeToCompletion) + "s")
    });

    auto renderer = Renderer(container, [&]{
        return vbox({
            rootFinderOneBox,
            rootFinderTwoBox,
            rootFinderThreeBox,
            exitButton,
        });
    });

    screen.Loop(renderer);
}

int main(){
    printAsciiTitle();

    DoFTXUI();

    return 0;

    /*for(auto rootFinder : rootFinders){
        rootFinder->isInProgress = true;

        while(programTime < programDuration) {
            auto currentTime = std::chrono::system_clock::now();
            programTime += currentTime - lastFrameTime;
            lastFrameTime = currentTime;
            auto root = getRoots(float(currentNumber));
            currentNumber += numberIncrement;
            DoFTXUI();
        }

        rootFinder->isInProgress = false;
        rootFinder->hasBeenCompleted = true;
        rootFinder->timeToCompletion = programTime.count();
        rootFinder->highestNumber = currentNumber;
        rootFinder->averageTimePerRoot = rootFinder->timeToCompletion / rootFinder->highestNumber;

        programTime = std::chrono::duration<float>(0.0f);
        currentNumber = 0;
    }
    DoFTXUI();
    return 0;
    */
}