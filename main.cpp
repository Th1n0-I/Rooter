#include <iostream>
#include <chrono>

auto lastFrameTime = std::chrono::system_clock::now();
std::chrono::duration<float> programTime = std::chrono::duration<float>(0.0f);

auto currentNumber = 0;

float getRootOne(float x) {
    return sqrt(x);
}

int main(){
    while (programTime < std::chrono::seconds(5)) {
        auto currentTime = std::chrono::system_clock::now();
        auto deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        programTime += deltaTime;
        auto root = getRootOne(currentNumber);
        currentNumber++;
        std::cout << "Number:" << currentNumber << " Root:" << root << " Program time: " << programTime.count() << " seconds" << std::endl;
    }
    std::cout << "Hello Flavortown!" << std::endl;
    return 0;
}