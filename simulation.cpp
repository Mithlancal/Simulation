#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Clear terminal screen
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1;1H";
#endif
}

int main() {
    // Physics variables
    double position = 18.0;
    double velocity = 0.0;

    const double gravity = -9.81;
    const double dt = 0.05;
    const double bounceFactor = 0.82;

    // Screen settings
    const int screenHeight = 25;
    const int screenWidth = 15;

    // Trail positions
    vector<int> trail;

    while (true) {
        // Physics update
        velocity += gravity * dt;
        position += velocity * dt;

        // Ground collision
        if (position <= 0) {
            position = 0;
            velocity = -velocity * bounceFactor;

            // Stop simulation if energy too low
            if (abs(velocity) < 0.5) {
                velocity = 0;
                break;
            }
        }

        // Convert physics position to screen row
        int ballRow = screenHeight - 2 - static_cast<int>(position);

        // Save trail
        trail.push_back(ballRow);
        if (trail.size() > 5)
            trail.erase(trail.begin());

        // Clear screen
        clearScreen();

        // Draw scene
        for (int row = 0; row < screenHeight; row++) {

            bool drawn = false;

            // Draw ball
            if (row == ballRow) {
                cout << "      O\n";
                drawn = true;
            }

            // Draw trail
            if (!drawn) {
                for (size_t t = 0; t < trail.size(); t++) {
                    if (row == trail[t]) {
                        char trailChar;

                        switch (t) {
                            case 0: trailChar = '.'; break;
                            case 1: trailChar = ':'; break;
                            case 2: trailChar = '*'; break;
                            default: trailChar = '\''; break;
                        }

                        cout << "      ";
                        cout << trailChar << "\n";

                        drawn = true;
                        break;
                    }
                }
            }

            // Draw ground
            if (!drawn) {
                if (row == screenHeight - 1)
                    cout << "===============\n";
                else
                    cout << "\n";
            }
        }

        // Display info
        cout << "\nHeight   : " << position;
        cout << "\nVelocity : " << velocity;
        cout << "\nPress CTRL+C to exit\n";

        // Frame delay
        this_thread::sleep_for(chrono::milliseconds(40));
    }

    cout << "\nBall stopped bouncing.\n";

    return 0;
}
