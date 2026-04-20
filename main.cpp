#include <iostream>
#include <chrono>

//? Settings
auto programDuration = std::chrono::seconds(20);
auto numberIncrement = 10000;


auto lastFrameTime = std::chrono::system_clock::now();
std::chrono::duration<float> programTime = std::chrono::duration<float>(0.0f);

auto currentNumber = 0;

float getRootOne(float x) {
    return sqrt(x);
}

int main(){
    while (programTime < programDuration) {
        auto currentTime = std::chrono::system_clock::now();
        auto deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        programTime += deltaTime;
        auto root = getRootOne(currentNumber);
        currentNumber += numberIncrement;
        std::cout << "Number:" << currentNumber << " Root:" << root << " Program time: " << programTime.count() << " seconds" << std::endl;
    }
    std::cout << "Found " << currentNumber/numberIncrement << " roots in " << programTime.count() << " seconds with an average of " << programTime.count() / (currentNumber/numberIncrement) << " seconds per root at " << numberIncrement << " increment" << std::endl;
    return 0;
}