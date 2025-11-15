#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int BS(vector<int> &arr, int n, int k)
{
    int l = 0, r = n-1;

    while (l <= r){
        int m = (l+r)/2;
        if(k == arr[m]) return arr[m];
        else if (k < arr[m]) r = m-1;
        else if (k > arr[m] && k < arr[m+1]){
            int diferenca1 = abs(k - arr[m]);
            int diferenca2 = abs(arr[m+1] - k);
            if (diferenca1 > diferenca2) return arr[m+1];
            else return arr[m];
        }
        else l = m+1;
    }
    return -1;
}

int main ()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, perguntas, num;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    sort(arr.begin(), arr.end());
    cin >> perguntas;

    for (int i = 0; i < perguntas; i++){

        cin >> num;
        int resposta = BS(arr, n, num);
        cout << resposta << "\n";
    }
    return 0;
}