#include <iostream>
#include <thread>
#include <chrono>

int main() {
    double position = 15.0;
    double velocity = 0.0;
    const double gravity = -9.8;
    const double dt = 0.1;
    const double bounceFactor = 0.8;

    const int screenHeight = 20;

    while (true) {
        // Physics update
        velocity += gravity * dt;
        position += velocity * dt;

        // Bounce
        if (position <= 0) {
            position = 0;
            velocity = -velocity * bounceFactor;
        }

        // Convert position to screen row
        int ballRow = screenHeight - static_cast<int>(position);

        // Clear screen
        std::cout << "\033[2J\033[1;1H";

        // Draw scene
        for (int i = 0; i < screenHeight; i++) {
            if (i == ballRow)
                std::cout << "   O   \n";
            else if (i == screenHeight - 1)
                std::cout << "-------\n"; // ground
            else
                std::cout << "       \n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(80));
    }

    return 0;
}