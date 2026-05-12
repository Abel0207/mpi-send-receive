#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define ROUNDS 1000

int main(int argc, char *argv[]) {
    int id, p, r;
    double t_start, t_end, t_oneway;
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    if (p != 2) {
        if (!id) printf("Usar exactamente 2 processos.\n");
        MPI_Finalize();
        return 1;
    }

    /* Testar tamanhos de 1 byte até 1 MB */
    int sizes[] = {1, 4, 64, 256, 1024, 4096, 65536, 262144, 1048576};
    int nsizes = sizeof(sizes) / sizeof(sizes[0]);

    if (!id) printf("%-12s %-15s %-15s\n",
                    "Tamanho(B)", "T one-way(us)", "Largura Banda(MB/s)");

    for (int s = 0; s < nsizes; s++) {
        char *buf = malloc(sizes[s]);

        MPI_Barrier(MPI_COMM_WORLD);
        t_start = MPI_Wtime();

        for (r = 0; r < ROUNDS; r++) {
            if (id == 0) {
                MPI_Send(buf, sizes[s], MPI_BYTE, 1, 0, MPI_COMM_WORLD);
                MPI_Recv(buf, sizes[s], MPI_BYTE, 1, 0, MPI_COMM_WORLD, &status);
            } else {
                MPI_Recv(buf, sizes[s], MPI_BYTE, 0, 0, MPI_COMM_WORLD, &status);
                MPI_Send(buf, sizes[s], MPI_BYTE, 0, 0, MPI_COMM_WORLD);
            }
        }

        t_end = MPI_Wtime();
        /* Dividir por 2 para obter tempo one-way */
        t_oneway = (t_end - t_start) / (2.0 * ROUNDS);

        if (!id)
            printf("%-12d %-15.2f %-15.2f\n",
                   sizes[s],
                   t_oneway * 1e6,
                   sizes[s] / (t_oneway * 1024.0 * 1024.0));

        free(buf);
    }

    MPI_Finalize();
    return 0;
}