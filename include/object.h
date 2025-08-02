#ifndef OBJECT_H
#define OBJECT_H

#include <vector>

#include "ref.h"
#include "transform.h"
#include "component.h"

#include <iostream>

struct Application;

class Object {
    private:
        ref<Object> myself { this };
        ref<Transform> transform { new Transform() };
        std::vector<ref<Component>*> components {};
        bool alive { true };

    public:
        Object(std::vector<Component*> cmps) {
            for (Component* cmp : cmps) addComponent(cmp);
        };

        ~Object() {
            if (alive == false) return;

            for (ref<Component>* cmp_ref : components) {
                cmp_ref->destroy();
                delete cmp_ref;
            }

            alive = false;
        }

        void start(Application* app);

        void run(Application* app);

        void render(Application* app);

        ref<Transform> getTransform() { return transform; };

        std::vector<ref<Component>*>* getComponents() { return &components; };

        /**
         * Note: this functon takes ownership of `cmp`!
         */
        void addComponent(Component* cmp);

        template <typename Comp>
        ref<Comp> findComponent() {
            for (ref<Component>* cmp_ref : components) {
                Comp* cmp = dynamic_cast<Comp*>(*(*cmp_ref));
                if (cmp) return ref (cmp, (*cmp_ref).siblings());
            }

            return nullptr;
        }
};

#endif