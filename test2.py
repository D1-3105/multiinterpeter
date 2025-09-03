import pathlib
import time
import _xxsubinterpreters as interpreters
import _xxinterpchannels as channels

import threading


interpreter_worker = (pathlib.Path(__file__).parent / "tests" / "test.py").read_text()


class SubinterpreterWorker(threading.Thread):

    def __init__(self, number: int, daemon: bool):
        self.worker_number = number
        self.interp = interpreters.create()
        self.channel = channels.create()
        super().__init__(target=self.run, daemon=daemon)

    def run(self):
        interpreters.run_string(
            self.interp,
            interpreter_worker,
            shared={
                'THREAD_IDX': self.worker_number,
                'channel_id': self.channel,
            }
        )

    def stop(self):
        print("Sending stop signal to worker {}".format(self.worker_number))

workers = []

for i in range(4):
    worker = SubinterpreterWorker(i, daemon=False)
    worker.start()
    workers.append(worker)

for worker in workers:
    worker.join()
