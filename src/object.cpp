#include "object.h"

#include "app.h"
#include "component.h"

void Object::start(Application* app) {
    for (ref<Component>* cmp : components) (*cmp)->start(app);
}

void Object::run(Application* app) {
    for (ref<Component>* cmp : components) (*cmp)->run(app);
}

void Object::render(Application* app) {
    for (ref<Component>* cmp : components) (*cmp)->render(app);
}


void Object::addComponent(Component* cmp) {
    cmp->initialise(myself, transform);
    components.push_back(new ref(cmp));
}