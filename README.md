# Factory code workspace

Edit product sources here. Test sources are under `tests/`.
`.ejad-candidate.json` identifies the candidate and its review state; a Git commit is not engineering approval.
Frozen review packets and execution evidence remain in the parent project's `.factory/` directory.

## C11 UDS + ISO-TP host demonstrator

The server implements its transport in C over raw Linux SocketCAN and supports UDS services 0x10, 0x27, 0x22 and 0x31. This is a synthetic demonstration candidate under engineering review. The seed/key algorithm is demonstration-only; physical protection remains external. Host checks do not establish certification, target timing or independent acceptance.

Build and exercise the executable's usage path:

```bash
make
make smoke
```

When an authorized bench interface is available, the entry point is `./build/ejad_server vcan0`. This repository does not provision CAN interfaces. External Python acceptance uses the separately managed udsoncan/can-isotp/python-can client; those results remain pending their required evidence and review.

The current review identity is in `.ejad-candidate.json`. Product sources live in `src/`; frozen author-side regression harnesses are under `tests/construction/`. Factory SWE.4, SWE.5 and SWE.6 submissions add their current sources under `tests/unit/`, `tests/integration/` and `tests/software/`. Source references, the workflow database and review history remain in the factory workspace outside this code repository.
