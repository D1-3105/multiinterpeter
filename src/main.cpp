#include "Python.h"
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <mutex>
#include <queue>

std::queue<void*> interpreterQueue;



void pyLifespan(const std::string& pyPath, int threadIdx, PyThreadState* mainState) {
    
    std::cout << "Starting pyLifespan with path: " << pyPath << ", thread_idx: " << threadIdx << std::endl;
    PyGILState_STATE gstate = PyGILState_Ensure();

    auto ts = Py_NewInterpreter();
    PyThreadState_Swap(ts);

    if (!ts) {
        std::cerr << "Failed to create new interpreter" << std::endl;
        PyGILState_Release(gstate);
        return;
    }
    std::cout << "Created new interpreter" << std::endl;
    
    try {
        std::string code = "globals()['THREAD_IDX'] = " + std::to_string(threadIdx);
        std::cout << "Executing code: " << code << std::endl;
        PyRun_SimpleString(code.c_str());
        
        FILE* f = fopen(pyPath.c_str(), "rb");
        if (!f) {
            std::cerr << "Could not open file: " << pyPath << std::endl;
            throw std::runtime_error("File not found");
        }
        std::cout << "Opened file successfully" << std::endl;
        
        PyRun_SimpleFile(f, pyPath.c_str());
        std::cout << "Executed Python file" << std::endl;
        fclose(f);
        Py_EndInterpreter(ts);
        std::cout << "Ended interpreter" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
        Py_EndInterpreter(ts);
        throw;
    } catch (...) {
        std::cerr << "Unknown exception caught" << std::endl;
        Py_EndInterpreter(ts);
        throw;
    }
}

void pyLaunchControlledThreads(const std::string& pyPath, int n) {
    Py_Initialize();
    PyEval_InitThreads();
    PyThreadState* _main = PyThreadState_Get();
    PyEval_ReleaseLock();

    std::vector<std::thread> threads;
    for (int i = 0; i < n; ++i) {
        threads.emplace_back([i, &pyPath, &_main]() {
            pyLifespan(pyPath, i, _main);
        });
    }

    for (auto& t : threads) t.join();
    PyEval_AcquireLock();
    Py_Finalize();
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <python_script> <num_threads>\n";
        return 1;
    }

    std::string pyScript = argv[1];
    int n = std::atoi(argv[2]);

    pyLaunchControlledThreads(pyScript, n);
    return 0;
}