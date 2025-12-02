#include <iostream>

class ElevatorController {
public:
    ElevatorController() : state(0) {}  // start at 0 (00)

    // x = 1 -> up, x = 0 -> down
    void step(int x) {
        if (x == 1) {
            if (state < 3) state = state + 1;   // go up if not at top
        } else { // x == 0
            if (state > 0) state = state - 1;   // go down if not at ground
        }

        state = state & 0b11; 
    }

    // 0 -> 00, 1 -> 01, 2 -> 10, 3 -> 11
    unsigned getLights() const {
        return state;
    }

    void printLights() const {
        unsigned y = getLights();
        std::cout << "Current floor lights: "
                  << ((y >> 1) & 1)  // MSB
                  << ((y >> 0) & 1)  // LSB
                  << '\n';
    }

private:
    unsigned state;  // 2-bit state
};

int main() {
    ElevatorController ctrl;
    int x;

    std::cout << "Enter 1 for up, 0 for down:\n";

    while (std::cin >> x && (x == 0 || x == 1)) {
        ctrl.step(x);
        ctrl.printLights();
    }

    return 0;
}
