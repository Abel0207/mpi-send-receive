#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int id;
    char hostname[MPI_MAX_PROCESSOR_NAME];
    int namelen;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Get_processor_name(hostname, &namelen);

    printf("O Processo %d envia cumprimentos a partir da maquina %s!\n",
           id, hostname);

    MPI_Finalize();
    return 0;
}