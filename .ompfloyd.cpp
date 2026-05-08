#include<bits/stdc++.h>
using namespace std;

int main(int argc,char* argv[]){

    if(argc<2){
        return 0;
    }

    string fileName=argv[1];

    ofstream out(fileName,ios::app);

    string code=R"(#include<bits/stdc++.h>
#include<omp.h>
using namespace std;
#define INF 1000000000

int main(){
    int n;
    cin>>n;

    vector<vector<int>>dist(n,vector<int>(n));

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>dist[i][j];
        }
    }

    for(int k=0;k<n;k++){
        #pragma omp parallel
        {
            #pragma omp single
            {
                for(int i=0;i<n;i++){
                    for(int j=0;j<n;j++){
                        #pragma omp task firstprivate(i,j,k)
                        {
                            if(dist[i][k]!=INF&&dist[k][j]!=INF){
                                dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j]);
                            }
                        }
                    }
                }

                #pragma omp taskwait
            }
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(dist[i][j]==INF) cout<<"INF ";
            else cout<<dist[i][j]<<" ";
        }
        cout<<"\n";
    }

    return 0;
})";

    out<<"\n"<<code;

    out.close();

    return 0;
}