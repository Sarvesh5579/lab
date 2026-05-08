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
int main(int argc,char* argv[]){
    int rank,size;
    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    if(size!=4){
        MPI_Finalize();
        return 0;
    }
    int n;
    vector<int> sendbuf;
    vector<int> recvbuf;
    vector<int> finalbuf;
    if(rank==0){
        n=2;
        sendbuf.resize(4*n);
        for(int i=0;i<4*n;i++){
            sendbuf[i]=i+1;
        }
    }
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Bcast(&n,1,MPI_INT,0,MPI_COMM_WORLD);
    recvbuf.resize(n);
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Scatter(sendbuf.data(),n,MPI_INT,
                recvbuf.data(),n,MPI_INT,
                0,MPI_COMM_WORLD);
    cout<<"Process "<<rank<<" received: ";
    for(int i=0;i<n;i++){
        cout<<recvbuf[i]<<" ";
    }
    cout<<endl;
    for(int i=0;i<n;i++){
        recvbuf[i]*=2;
    }
    cout<<"Process "<<rank<<" processed: ";
    for(int i=0;i<n;i++){
        cout<<recvbuf[i]<<" ";
    }
    cout<<endl;
    if(rank==0){
        finalbuf.resize(4*n);
    }
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Gather(recvbuf.data(),n,MPI_INT,
               finalbuf.data(),n,MPI_INT,
               0,MPI_COMM_WORLD);
    if(rank==0){
        cout<<"Final Gathered Array: ";
        for(int i=0;i<4*n;i++){
            cout<<finalbuf[i]<<" ";
        }
        cout<<endl;
    }
    MPI_Finalize();
    return 0;
})";
    out<<"\n"<<code;
    out.close();
    return 0;
}