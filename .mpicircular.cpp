#include<bits/stdc++.h>
using namespace std;
int main(int argc,char* argv[]){
    if(argc<2){
        return 0;
    }
    string fileName=argv[1];
    ofstream out(fileName,ios::app);
    string code=R"(#include<bits/stdc++.h>
#include<mpi.h>
using namespace std;
#define MAX_SIZE 1000000
int main(int argc,char* argv[]){
    int rank,size,msg_size;
    char *buf;
    MPI_Status status;
    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    if(size!=3){
        MPI_Finalize();
        return 0;
    }
    for(msg_size=1;msg_size<=MAX_SIZE;msg_size*=2){
        buf=new char[msg_size];
        if(rank==0){
            MPI_Send(buf,msg_size,MPI_CHAR,1,0,MPI_COMM_WORLD);
            MPI_Recv(buf,msg_size,MPI_CHAR,2,0,MPI_COMM_WORLD,&status);
        }
        else if(rank==1){
            MPI_Recv(buf,msg_size,MPI_CHAR,0,0,MPI_COMM_WORLD,&status);
            MPI_Send(buf,msg_size,MPI_CHAR,2,0,MPI_COMM_WORLD);
        }
        else if(rank==2){
            MPI_Recv(buf,msg_size,MPI_CHAR,1,0,MPI_COMM_WORLD,&status);
            MPI_Send(buf,msg_size,MPI_CHAR,0,0,MPI_COMM_WORLD);
        }
        delete[] buf;
        MPI_Barrier(MPI_COMM_WORLD);
    }
    MPI_Finalize();
    return 0;
})";
    out<<"\n"<<code;
    out.close();
    return 0;
}