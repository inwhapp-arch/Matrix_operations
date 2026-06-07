#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

int main()
{
    
    double a[100][100];
    double det=1;
    double dot=0;
    const double eps = 1e-9;
    int n,p2,m,gasit,p=0;
    int rang=0,c,suma[100],scalar[100],q=0;
    cout<<endl;
    
    cin>>n;
    
    cin>>m;
    for(int i=0;i<n;i++)
    {
        scalar[i]=1;
        suma[i]=0;
    }

    //citire matrice
    
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            cin>>a[i][j];
        }
    }
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            suma[q]+=a[i][j];
            scalar[q]*=a[i][j];
        }
        q++;
    }

    for(int j=0;j<m;j++)
    {
        for(int i=p+1;i<n;i++)
        {
            if(fabs(a[i][j])>eps)
            {
                if(fabs(a[p][j])>eps)
                {
                    dot=a[i][j]/a[p][j];
                    for(int k=0;k<m;k++)
                    {
                        a[i][k]=a[i][k]-(dot*a[p][k]);
                    }
                }
                else
                {
                    gasit=0;
                    p2=p+1;
                    do
                    {
                        if(p2==i)
                            p2++;
                        else if (fabs(a[p2][j]) < eps)
                            p2++;    
                        else if (fabs(a[p2][j]) > eps)
                            gasit=1;
                    }while(fabs(a[p2][j])<eps&&p2<n);
                    if(gasit==1)
                    {
                        dot=a[i][j]/a[p2][j];
                        for(int k=0;k<m;k++)
                        {
                            a[i][k]=a[i][k]-(dot*a[p2][k]);
                        }
                    }
                    else
                    {
                        det=det*(-1);
                        for(int k=0;k<m;k++)
                        {
                            swap(a[i][k],a[p][k]);
                        }
                    }
                    
                }
            }
           
        }
        p++;
    }
    
    for(int i=0;i<n;i++)
    {
       det=det*a[i][i]; 
    }
    int r=0;
    
    double a2[100][100];
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            a2[i][j]=a[i][j];
        }
    }
    
    for(int i=0;i<n;i++)
    {
        r=0;
        while (a2[i][r]==0&&r<m)
        {
            r++;
        }
        if (fabs(a2[i][r]) > 1e-9)
        {
            for(int k=0;k<m;k++)
                a2[i][k]=a2[i][k]/a2[i][r];
        }
        for(int k = i-1; k >= 0; k--)
        {
            if(fabs(a2[k][r]) > 1e-9) {
                double dot = a2[k][r];
                for(int l = 0; l < m; l++)
                    a2[k][l] -= dot * a2[i][l];
            }
        }
        for(int k = i+1; k <n; k++)
        {
            if(fabs(a2[k][r]) > 1e-9) {
                double dot = a2[k][r];
                for(int l = 0; l < m; l++)
                    a2[k][l] -= dot * a2[i][l];
            }
        }

    }
    
    for(int i=0;i<n;i++)
    {
        c=0;
        for(int j=0;j<m;j++)
        {
            if(fabs(a2[i][j]) > 1e-9)
                c=1;
        }
        if(c==1)
            rang++;
    }
    
    
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            cout<<" | "<<a[i][j]<<" | ";
        }
        cout<<endl;

    }
    cout<<endl;
    
    
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            cout<<" | "<<a2[i][j]<<" | ";
        }
        cout<<endl;

    }
    cout<<endl;
    
    if(n==m)
        cout<<det;
    else
        cout<<"ERR";
    cout<<endl<<rang<<endl;
    if (rang==n)
        cout<<"yes";
    else if (rang<n)
        cout<<"no";
    cout<<endl;
    //afisarea sumei vectorilor
    cout<<"s:" <<endl;
    for (int i=0;i<n;i++)
    {
        cout<<suma[i]<<" x"<<i<<" ";
    }
    cout<<endl;
    cout<<"p: "<<endl;
    for (int i=0;i<n;i++)
    {
        cout<<scalar[i]<<" x"<<i<<" ";
    }

    cin.get();
    return 0;

}