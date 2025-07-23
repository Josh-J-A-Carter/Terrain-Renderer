// #include <vector>

// #include "context.h"
// #include "object.h"
// #include "component.h"

// template <typename Comp>
// Comp* Context::findComponent() {
//     if (!currentObject) return nullptr;

//     std::vector<Component>* components = currentObject->getComponents();

//     for (Component* component : *components) {
//         Comp* cmp = dynamic_cast<Comp*>(component);
//         if (cmp) return cmp;
//     }

//     return nullptr;
// }