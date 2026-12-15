// Deliberately vulnerable. Each flaw is marked with "@sast CWE"; "@safe" marks code that must not be reported.
#include <cstring>
#include <iostream>
#include <memory>
#include <string>

class Session {
public:
    explicit Session(const char *user) {
        data = new char[32];
        std::strcpy(data, user); // @sast CWE-122 Heap buffer overflow
    }
    ~Session() { delete data; } // @sast CWE-762 Mismatched new[] and delete
    const char *user() const { return data; }

private:
    char *data;
};

static const char *dangling() {
    std::string s = "session";
    return s.c_str(); // @sast CWE-562 Pointer to a destroyed local
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    Session s(argv[1]);
    auto safe = std::make_unique<std::string>(argv[1]); // @safe CWE-401 Memory owned by a smart pointer
    std::cout << s.user() << dangling() << *safe << "\n";
    return 0;
}
