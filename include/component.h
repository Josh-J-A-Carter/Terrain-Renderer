#ifndef COMPONENT_H
#define COMPONENT_H

#include "ref.h"

struct Application;
class Object;
class Transform;

class Component {
    protected:
        ref<Object> object {};
        ref<Transform> transform {};

    public:
        void initialise(ref<Object> obj, ref<Transform> trans) {
            object = obj;
            transform = trans;
        }

        virtual void start(Application* app) {}

        virtual void run(Application* app) {}

        virtual void render(Application* app) {}
};

#endif
