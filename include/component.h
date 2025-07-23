#ifndef COMPONENT_H
#define COMPONENT_H

#include "ref.h"

struct Context;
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

        virtual void start(Context* context) {}

        virtual void run(Context* context) {}
};

#endif
