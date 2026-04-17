#ifndef DRAWABLE_H
#define DRAWABLE_H

class Renderable {

protected:
    Renderable();

public:
    virtual ~Renderable();

    virtual void update(double millis) = 0;
    virtual void draw() = 0;
    virtual void click(double x, double y);

};

#endif
