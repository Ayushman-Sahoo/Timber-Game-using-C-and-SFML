#include <SFML/Graphics.hpp>   // Include the SFML graphics module
using namespace sf;

int main() {
    // Create a video mode object with resolution 1920x1080
    VideoMode vm(1920, 1080);

    // Create the main game window with the given video mode and title
    RenderWindow window(vm, "Timber Game!!!");

    // Define a view covering the entire window area
    View view(FloatRect(0, 0, 1920, 1080));
    window.setView(view);

    // Main game loop: runs until the window is closed
    while (window.isOpen()) {
        Event event;
        // Process all events (like closing the window)
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();  // Close the window when the "X" is clicked
        }

        // Clear the window (erase previous frame)
        window.clear();

        // Display the contents of the current frame
        window.display();
    }
    return 0;   // Exit the program
}
