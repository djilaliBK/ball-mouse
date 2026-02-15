#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <cmath>

#define WIDTH 800
#define HEIGHT 600

using namespace std;
using namespace sf;

int main(){
    RenderWindow window(VideoMode(800, 600), "SFML works!");

    // For Others
    vector<Vector2f> positionAB;
    vector<Vector2f> velocityAB;

    // For Head
    Vector2f position(WIDTH/2, HEIGHT/2);
    Vector2f velocity(0.f, 0.f);

    float n = 60;
    float radius = 3.f;
    float mass = 1; // kg
    float length = radius*2;
    float k = 300;

    /////////////// Head
    CircleShape head(radius);

    head.setPosition(position);
    head.setOrigin(Vector2f(radius, radius));
    head.setFillColor(Color::Green);

    // For Others

    vector<CircleShape> others;

    for(int i=0; i<n; i++){
        CircleShape other(radius);

        positionAB.push_back(Vector2f(WIDTH/2 - radius*2 * (i + 1), HEIGHT/2));
        velocityAB.push_back(Vector2f(0.f, 0.f));

        other.setPosition(positionAB[i]);
        other.setOrigin(Vector2f(radius, radius));
        other.setFillColor(Color::Black);

        others.push_back(other);
    }

    Clock clock;

    while (window.isOpen()){
        Event event;

        Vector2i mouseI = Mouse::getPosition(window);
        Vector2f mouseF = Vector2f(mouseI);

        // For Head

        Vector2f diffHM = mouseF - position;

        float distanceHM = sqrt(diffHM.x*diffHM.x + diffHM.y*diffHM.y);

        Vector2f directionHM = diffHM / distanceHM;

        float dt = clock.restart().asSeconds();

        Vector2f Fs = k * (distanceHM) * directionHM;

        Vector2f accelerationHM = Fs / mass;

        velocity += accelerationHM * dt;
        velocity *= 0.9f;

        position += velocity * dt;

        // For Others

        Vector2f temp = position;

        for(int i=0; i<n; i++){
            Vector2f diffAB = temp - positionAB[i];

            float dAB = sqrt(diffAB.x*diffAB.x + diffAB.y*diffAB.y);

            Vector2f directionAB = diffAB / dAB;

            Vector2f stringForceAB = k * (dAB - length) * directionAB;

            Vector2f accelerationAB = stringForceAB / mass;

            velocityAB[i] += accelerationAB * dt;
            velocityAB[i] *= 0.9f;
            positionAB[i] += velocityAB[i] * dt;

            float error = dAB - length;
            positionAB[i] += directionAB * (error*0.5f);

            others[i].setPosition(positionAB[i]);

            temp = positionAB[i];
        }

        while (window.pollEvent(event)){
            if (event.type == Event::Closed) window.close();
        }

        head.setPosition(position);

        window.clear(Color::White);
        window.draw(head);

        temp = position;

        for(int i=0; i<n; i++){
            Vertex line[] = {
                Vertex(temp, Color::Black),
                Vertex(positionAB[i], Color::Black)
            };
            window.draw(others[i]);
            window.draw(line, 2, Lines);

            temp = positionAB[i];
        }
        window.display();
    }

    return 0;
}
