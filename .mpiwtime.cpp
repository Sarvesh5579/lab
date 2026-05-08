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
#define TESTS 100
int main(int argc,char* argv[]){
    int rank,size;
    MPI_Status status;
    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    int next=(rank+1)%size;
    int prev=(rank-1+size)%size;
    if(rank==0){
        cout<<"Message Size (doubles) Avg. Latency per round-trip [ms]"<<endl;
    }
    for(int msg_size=1;msg_size<=1000;msg_size*=10){
        double *buf=new double[msg_size];
        double total=0;
        for(int t=0;t<TESTS;t++){
            MPI_Barrier(MPI_COMM_WORLD);
            double start,end;
            if(rank==0){
                start=MPI_Wtime();
                MPI_Send(buf,msg_size,MPI_DOUBLE,next,0,MPI_COMM_WORLD);
                MPI_Recv(buf,msg_size,MPI_DOUBLE,prev,0,MPI_COMM_WORLD,&status);
                end=MPI_Wtime();
                total+=(end-start);
            }
            else{
                MPI_Recv(buf,msg_size,MPI_DOUBLE,prev,0,MPI_COMM_WORLD,&status);
                MPI_Send(buf,msg_size,MPI_DOUBLE,next,0,MPI_COMM_WORLD);
            }
        }
        if(rank==0){
            double avg=(total/TESTS)*1000.0;
            cout<<msg_size<<" "<<avg<<endl;
        }
        delete[] buf;
    }
    MPI_Finalize();
    return 0;
})";

    out<<"\n"<<code;

    out.close();

    return 0;
}