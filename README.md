# Matrix Multiplication using MPI

## Objective

Implement parallel matrix multiplication using MPI (Message Passing Interface).

---

## Requirements

- MPI (OpenMPI or MPICH)
- GCC Compiler

---

## Compilation

```bash
make
```

---

## Execution

```bash
mpirun -np 4 ./matrix
```

---

## Project Structure

```
mpi-matrix-multiplication
│
├── include
├── src
├── Makefile
├── README.md
└── .gitignore
```

---

## MPI Functions Used

- MPI_Init()
- MPI_Comm_rank()
- MPI_Comm_size()
- MPI_Bcast()
- MPI_Scatter()
- MPI_Gather()
- MPI_Finalize()

---

## Algorithm

1. Initialize MPI.
2. Create matrices A and B.
3. Broadcast matrix B.
4. Scatter rows of A among processes.
5. Each process computes its assigned rows.
6. Gather the results.
7. Print the final matrix.
8. Finalize MPI.