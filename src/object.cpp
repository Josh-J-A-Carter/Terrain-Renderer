#include "object.h"

#include "context.h"
#include "component.h"

void Object::start(Context* context) {
    context->setCurrentObject(myself);
    
    for (ref<Component>* cmp : components) (*cmp)->start(context);
    
    context->setCurrentObject(nullptr);
}

void Object::run(Context* context) {
    context->setCurrentObject(myself);

    for (ref<Component>* cmp : components) (*cmp)->run(context);

    context->setCurrentObject(nullptr);
}

void Object::addComponent(Component* cmp) {
    cmp->initialise(myself, transform);
    components.push_back(new ref(cmp));
}