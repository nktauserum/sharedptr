#include <stdint.h>
#include <atomic>
#include <stdio.h>

class ControlBlock {
public:
    std::atomic<uint64_t> ref;

    ControlBlock() {
       ref.store(1); 
    }
}; 


template <typename T> class SharedPointer {
private:
    ControlBlock *ctrl;
    T *raw_pointer;

public:
    T& operator*() {
        return *raw_pointer;
    }

    // constructors, destructors
    ~SharedPointer() {
        if (ctrl->ref.fetch_add(-1) == 0) {
            delete ctrl;
            delete raw_pointer;
        }
    };

    SharedPointer(SharedPointer const& b) {
       this->ctrl = b.ctrl;
       this->ctrl->ref.fetch_add(1);
       raw_pointer = b.raw_pointer;
    }

    SharedPointer(T* ptr) {
        ctrl = new ControlBlock;
        raw_pointer = ptr;
    }
};

int main(void) {
    int* raw_ptr = new int(5);
    SharedPointer a = SharedPointer<int>(raw_ptr);

    printf("a = %d\n", *a);

    return 0;
}
