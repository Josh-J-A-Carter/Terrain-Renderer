#ifndef REF_H
#define REF_H

#include <vector>

template <typename T>
struct ref {
    private:
        T* ptr { nullptr };
        std::vector<ref<T>*>* sibling_references { nullptr };

    public:
        ref(T* ptr) : ptr { ptr } {
            sibling_references = new std::vector<ref<T>*>();
            sibling_references->push_back(this);
        }

        ref(ref<T>& existing) {
            if (!existing.sibling_references) return;

            existing.sibling_references->push_back(this);
            ptr = existing.ptr;
            sibling_references = existing.sibling_references;
        }

        ~ref() {
            // Need to remember to remove old references from the list of refs!
            // Otherwise, we'll have references to free'd data

            // If the reference has already been made invalid, we're done.
            if (!sibling_references) return;

            int index { -1 };
            for (int i = 0 ; i < sibling_references->size() ; i += 1) {
                if (sibling_references->at(i) == this) index = i;
            }

            if (index < 0) return;

            sibling_references->erase(sibling_references->begin() + index);
        }

        T* operator->() const noexcept {
            return ptr;
        }

        T* operator*() const noexcept {
            return ptr;
        }

        void invalidate() {
            if (!ptr) return;

            if (!sibling_references) return;

            std::vector<ref<T>*>* refs { sibling_references };
            
            for (ref<T>* r : *sibling_references) {
                r->sibling_references = nullptr;
                r->ptr = nullptr;
            }

            delete refs;
        }
};

#endif