#ifndef COMPONENT_H
#define COMPONENT_H

struct Context;
class Object;
class Transform;

class Component {
    protected:
        Object* object {};
        Transform* transform {};

    public:
        void initialise(Object* obj, Transform* trans) { object = obj; transform = trans; }

        virtual void start(Context* context) {}

        virtual void run(Context* context) {}
};

#endif
