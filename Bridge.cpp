#include <iostream>
#include <memory>

// Implementor
class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void renderCircle(float radius) const = 0;
    virtual void renderSquare(float side) const = 0;
};

// Concrete Implementors
class OpenGLRenderer : public Renderer {
public:
    void renderCircle(float radius) const override {
        std::cout << "[OpenGL] Drawing circle with radius " << radius << "\n";
    }
    void renderSquare(float side) const override {
        std::cout << "[OpenGL] Drawing square with side " << side << "\n";
    }
};

class DirectXRenderer : public Renderer {
public:
    void renderCircle(float radius) const override {
        std::cout << "[DirectX] Drawing circle with radius " << radius << "\n";
    }
    void renderSquare(float side) const override {
        std::cout << "[DirectX] Drawing square with side " << side << "\n";
    }
};

// Abstraction
class Shape {
protected:
    std::shared_ptr<Renderer> renderer; // The Bridge

public:
    explicit Shape(std::shared_ptr<Renderer> r) : renderer(std::move(r)) {}
    virtual ~Shape() = default;

    virtual void draw() const = 0;
    virtual void resize(float factor) = 0;
};

// Refined Abstractions
class Circle : public Shape {
private:
    float radius;

public:
    Circle(std::shared_ptr<Renderer> r, float rad) 
        : Shape(std::move(r)), radius(rad) {}

    void draw() const override {
        renderer->renderCircle(radius);
    }

    void resize(float factor) override {
        radius *= factor;
    }
};

class Square : public Shape {
private:
    float side;

public:
    Square(std::shared_ptr<Renderer> r, float s) 
        : Shape(std::move(r)), side(s) {}

    void draw() const override {
        renderer->renderSquare(side);
    }

    void resize(float factor) override {
        side *= factor;
    }
};

// Client Code
int main() {
    auto opengl = std::make_shared<OpenGLRenderer>();
    auto directx = std::make_shared<DirectXRenderer>();

    // Combine any Shape with any Renderer at runtime
    Circle circle(opengl, 5.0f);
    Square square(directx, 10.0f);

    circle.draw();
    circle.resize(2.0f);
    circle.draw();

    square.draw();

    return 0;
}
