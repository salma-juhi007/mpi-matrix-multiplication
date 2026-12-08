#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include "../include/matrix.h"

void printMatrix(int matrix[N][N])
{
    for(int i=0;i<N;i++)
    {
        for(int j=0;j<N;j++)
            printf("%4d ",matrix[i][j]);

        printf("\n");
    }
}

int main(int argc,char *argv[])
{
    int rank,size;

    MPI_Init(&argc,&argv);

    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);

    if(N%size!=0)
    {
        if(rank==0)
            printf("Matrix size must be divisible by number of processes.\n");

        MPI_Finalize();
        return 0;
    }

    int A[N][N];
    int B[N][N];
    int C[N][N];

    int rows = N/size;

    int localA[rows][N];
    int localC[rows][N];

    if(rank==0)
    {
        int value=1;

        for(int i=0;i<N;i++)
        {
            for(int j=0;j<N;j++)
            {
                A[i][j]=value++;
            }
        }

        value=1;

        for(int i=0;i<N;i++)
        {
            for(int j=0;j<N;j++)
            {
                B[i][j]=value++;
            }
        }

        printf("Matrix A\n");
        printMatrix(A);

        printf("\nMatrix B\n");
        printMatrix(B);
    }

    MPI_Bcast(B,N*N,MPI_INT,0,MPI_COMM_WORLD);

    MPI_Scatter(A,
                rows*N,
                MPI_INT,
                localA,
                rows*N,
                MPI_INT,
                0,
                MPI_COMM_WORLD);

    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<N;j++)
        {
            localC[i][j]=0;

            for(int k=0;k<N;k++)
            {
                localC[i][j]+=localA[i][k]*B[k][j];
            }
        }
    }

    MPI_Gather(localC,
               rows*N,
               MPI_INT,
               C,
               rows*N,
               MPI_INT,
               0,
               MPI_COMM_WORLD);

    if(rank==0)
    {
        printf("\nResult Matrix\n");

        printMatrix(C);
    }

    MPI_Finalize();

    return 0;
}