#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N     (1 << 20)   /* 1M inteiros = 4 MB */
#define REPS  50

int main(int argc, char *argv[]) {
    int id, p, i, dest;
    int *buf;
    double t_bcast, t_individual, t_start;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    buf = (int*) malloc(N * sizeof(int));
    if (!id)
        for (i = 0; i < N; i++) buf[i] = i;

    /* ── Método 1: MPI_Bcast ── */
    MPI_Barrier(MPI_COMM_WORLD);
    t_start = MPI_Wtime();
    for (i = 0; i < REPS; i++)
        MPI_Bcast(buf, N, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Barrier(MPI_COMM_WORLD);
    t_bcast = (MPI_Wtime() - t_start) / REPS;

    /* ── Método 2: Envios individuais ── */
    MPI_Barrier(MPI_COMM_WORLD);
    t_start = MPI_Wtime();
    for (i = 0; i < REPS; i++) {
        if (id == 0) {
            for (dest = 1; dest < p; dest++)
                MPI_Send(buf, N, MPI_INT, dest, 0, MPI_COMM_WORLD);
        } else {
            MPI_Recv(buf, N, MPI_INT, 0, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
        }
    }
    MPI_Barrier(MPI_COMM_WORLD);
    t_individual = (MPI_Wtime() - t_start) / REPS;

    if (!id) {
        printf("Processos          = %d\n", p);
        printf("Tamanho array      = %d MB\n", N*4/1024/1024);
        printf("MPI_Bcast          = %.4f s\n", t_bcast);
        printf("Envios individuais = %.4f s\n", t_individual);
        printf("Speedup Bcast      = %.2fx\n", t_individual / t_bcast);
    }

    free(buf);
    MPI_Finalize();
    return 0;
}