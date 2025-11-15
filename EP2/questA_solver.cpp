#include <iostream>
#include <vector>

using namespace std;

int BS(vector<string> &arr, int n, string k)
{
    int l = 0, r = n-1;
    while(l <= r){
        int m = (r+l)/2;

        if (k == arr[m]) return 1;
        else if(k[0] < arr[m][0] || (k[0] == arr[m][0] && k[1] < arr[m][0])) r = m-1;
        else l = m+1;
    }
    return 0;
}

int main (){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, tentativas, pontos = 0;
    cin >> n;
    
    vector<string> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    cin >> tentativas;
    for (int i =0; i < tentativas; i++){
        string palavra;
        cin >> palavra;
        pontos += BS(arr, n, palavra);
    }

    cout << pontos;
    return 0;
}