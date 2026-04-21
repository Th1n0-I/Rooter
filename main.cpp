#include <iostream>
#include <chrono>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>

//? Settings
auto programDuration = std::chrono::seconds(10);
auto numberIncrement = 1;

bool firstRender = true;


auto lastFrameTime = std::chrono::system_clock::now();
std::chrono::duration<float> programTime = std::chrono::duration<float>(0.0f);

auto currentNumber = 0;

void DoFTXUI(){
    using namespace ftxui;


    Element document = hbox({
        ftxui::window(text("The window"), text("The element")) | flex,
    });


    auto screen = Screen::Create(
        Dimension::Full(),
        Dimension::Fit(document)
    );

    if(!firstRender){
        screen.ResetPosition(/*clear=*/true);
    }

    Render(screen, document);

    screen.Print();
    firstRender = false;
}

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

void printProgressBar(){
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
}

float getRootOne(float x) {
    return sqrt(x);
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

float getRootThree(float x){
    int million;
    int hunderdThousand;
    int tenThousand;
    int thousand;
    int hundred;
    int ten;
    int one;
    int decimalOne;
    int decimalTwo;
    int decimalThree;

    while(true){
        if (million * 1000000 * million * 1000000 > x){
            million --;
            million *= 1000000;
            break;
        }
        million ++;
    }
    while(true){
        if ((million + hunderdThousand * 100000) * (million + hunderdThousand * 100000) > x){
            hunderdThousand --;
            hunderdThousand *= 100000;
            break;
        }
        hunderdThousand ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand * 10000) * (million + hunderdThousand + tenThousand * 10000) > x){
            tenThousand --;
            tenThousand *= 10000;
            break;
        }
        tenThousand ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand * 1000) * (million + hunderdThousand + tenThousand + thousand * 1000) > x){
            thousand --;
            thousand *= 1000;
            break;
        }
        thousand ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred * 100) * (million + hunderdThousand + tenThousand + thousand + hundred * 100) > x){
            hundred --;
            hundred *= 100;
            break;
        }
        hundred ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten * 10) * (million + hunderdThousand + tenThousand + thousand + hundred + ten * 10) > x){
            ten --;
            ten *= 10;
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
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne * 0.1) * (million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne * 0.1) > x){
            decimalOne --;
            decimalOne *= 0.1;
            break;
        }
        decimalOne ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo * 0.01) * (million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo * 0.01) > x){
            decimalTwo --;
            decimalTwo *= 0.01;
            break;
        }
        decimalTwo ++;
    }
    while(true){
        if ((million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo + decimalThree * 0.001) * (million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo + decimalThree * 0.001) > x){
            decimalThree --;
            decimalThree *= 0.001;
            break;
        }
        decimalThree ++;
    }
    return million + hunderdThousand + tenThousand + thousand + hundred + ten + one + decimalOne + decimalTwo + decimalThree;
}

int main(){
    printAsciiTitle();

    while (programTime < programDuration) {
        auto currentTime = std::chrono::system_clock::now();
        auto deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        programTime += deltaTime;
        auto root = getRootOne(currentNumber);
        currentNumber += numberIncrement;
        DoFTXUI();
    }

    std::cout << "Found " << currentNumber/numberIncrement << " roots in " << programTime.count() << " seconds with an average of " << programTime.count() / (currentNumber/numberIncrement) << " seconds per root at " << numberIncrement << " increment" << std::endl;

    programTime = std::chrono::duration<float>(0.0f);
    currentNumber = 0;

    while (programTime < programDuration) {
        auto currentTime = std::chrono::system_clock::now();
        auto deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        programTime += deltaTime;
        auto root = getRootTwo(currentNumber);
        currentNumber += numberIncrement;
        DoFTXUI();
    }

    std::cout << "Found " << currentNumber/numberIncrement << " roots in " << programTime.count() << " seconds with an average of " << programTime.count() / (currentNumber/numberIncrement) << " seconds per root at " << numberIncrement << " increment" << std::endl;

    programTime = std::chrono::duration<float>(0.0f);
    currentNumber = 0;

    while (programTime < programDuration) {
        auto currentTime = std::chrono::system_clock::now();
        auto deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        programTime += deltaTime;
        auto root = getRootThree(currentNumber);
        currentNumber += numberIncrement;
        DoFTXUI();
    }

    std::cout << "Found " << currentNumber/numberIncrement << " roots in " << programTime.count() << " seconds with an average of " << programTime.count() / (currentNumber/numberIncrement) << " seconds per root at " << numberIncrement << " increment" << std::endl;
    return 0;
}