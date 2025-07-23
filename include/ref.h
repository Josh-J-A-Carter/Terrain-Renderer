#ifndef REF_H
#define REF_H

#include <vector>
#include <utility>
#include <functional>

#include <iostream>

#include <string>

typedef std::pair<void*, std::function<void()>> ref_ptr;

template <typename T>
struct ref {
    private:
        T* ptr { nullptr };
        // Hold vector of:
        //      pairs of:
        //          ptr to this data, and destructor
        std::vector<ref_ptr>* sibling_references { nullptr };
        
    public:
        // Empty ref
        ref() {}

        ref(T* ptr) : ptr { ptr } {
            sibling_references = new std::vector<ref_ptr>();
            sibling_references->push_back(std::pair((void*) this, [this]() {
                this->ptr = nullptr;
                this->sibling_references = nullptr;
            }));
        }

        // Copy
        ref(const ref<T>& existing) {
            // If the other ref is empty, this one should be too.
            if (!existing.sibling_references) return;

            existing.sibling_references->push_back(std::pair((void*) this, [this]() {
                this->ptr = nullptr;
                this->sibling_references = nullptr;
            }));
            ptr = existing.ptr;
            sibling_references = existing.sibling_references;
        }

        // Create a ref copy from another reference type (e.g. ref<Component> -> ref<Camera>)
        ref(T* new_ptr, std::vector<ref_ptr>* sibling_refs) {
            // If the other ref is empty, this one should be too.
            if (!sibling_refs) return;

            ptr = new_ptr;
            sibling_references = sibling_refs;

            sibling_refs->push_back(std::pair((void*) this, [this]() {
                this->ptr = nullptr;
                this->sibling_references = nullptr;
            }));
        }

        ~ref() {
            // Need to remember to remove old references from the list of refs!
            // Otherwise, we'll have references to free'd data

            // If the reference has already been made invalid, we're done.
            if (!sibling_references) return;

            int index { -1 };
            for (int i = 0 ; i < sibling_references->size() ; i += 1) {
                if (sibling_references->at(i).first == this) index = i;
            }

            if (index < 0) return;

            sibling_references->erase(sibling_references->begin() + index);

            // If this was the last element, delete the vector & data
            // Need to guarantee the data is only/exactly deleted once
            if (sibling_references->size() == 0) {
                delete sibling_references;
                delete ptr;
            }
        }

        T* operator->() const noexcept {
            return ptr;
        }

        T* operator*() const noexcept {
            return ptr;
        }

        void destroy() {
            if (!ptr) return;

            if (!sibling_references) return;

            std::vector<ref_ptr>* refs { sibling_references };
            T* r { ptr };
            
            // Need to guarantee the data is only deleted once, hence the lambda destruction fns
            // which just set the sibling references' data to null
            for (ref_ptr& r : *sibling_references) {
                r.second();
            }
            
            // 
            // Important !
            // We can't just do this in the destructor, because the sibling references will
            // have hanging pointers - this is the whole reason why this struct exists lol
            // 
            delete refs;
            delete r;
        }

        std::vector<ref_ptr>* siblings() { return sibling_references; }
};

#endif