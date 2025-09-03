import pathlib
import sys
import time

THREAD_IDX: int = globals().get("THREAD_IDX", 0)


def main():
    if THREAD_IDX == 0:
        sys.path[-1] = "/runware/oleg/multiinterpreter-cpp/.venv/lib/python3.12/site-packages"
        sys.path.insert(0, str(pathlib.Path(__file__).parent))
        print("Path replaced: ", sys.path)
        import numpy
        print(f"Numpy imported in {THREAD_IDX=}")
    else:
        time.sleep(2)
        try:
            import numpy
        except Exception as e:
            print(f"Exc in {THREAD_IDX=}: ", e)

if __name__ == "__main__":
    main()
