#ifndef OBJECT_H
#define OBJECT_H

#include <vector>

#include "transform.h"
#include "component.h"

struct Context;

class Object {
    private:
        Transform transform {};
        std::vector<Component*> components {};

    public:
        Object(std::vector<Component*> cmps) {
            for (Component* cmp : cmps) addComponent(cmp);
        };

        ~Object() {
            for (Component* cmp : components) delete cmp;
        }

        void start(Context* context);

        void run(Context* context);

        Transform* getTransform() { return &transform; };

        std::vector<Component*>* getComponents() { return &components; };

        void addComponent(Component* cmp);

        template <typename Comp>
        Comp* findComponent() {
            for (Component* component : components) {
                Comp* cmp = dynamic_cast<Comp*>(component);
                if (cmp) return cmp;
            }

            return nullptr;
        }
};

#endif