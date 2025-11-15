#include <iostream>
#include <vector>
using namespace std;

void HeapBottomUp(vector<int> &h, int n){
    for (int i = n/2; i >= 1; i--){
        int k = i;
        int v = h[k];
        bool heap = false;

        while(!heap && 2*k <= n){
            int j = 2*k;
            if (j < n){
                if (h[j] < h[j+1]) j++;
            }
            if (v >= h[j]) heap = true;
            else {
                h[k] = h[j];
                k = j;
            }
        }
        h[k] = v;
    }
}

void HeapSort(vector<int> &h){
    int n = h.size() - 1;
    int oldn = n;

    HeapBottomUp(h, n);

    for (int i = oldn; i >= 2; i--){
        swap(h[1], h[i]);
        n--;

        int k = 1;
        int v = h[k];
        bool heap = false;

        while(!heap && 2*k <= n){
            int j = 2*k;
            if (j < n){
                if (h[j] < h[j+1]) j++;
            }
            if (v >= h[j]) heap = true;
            else {
                h[k] = h[j];
                k = j;
            }
        }
        h[k] = v;
    }
}

int main (){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> Heap(n+1);
    
    for (int i = 1; i <= n; i++) cin >> Heap[i];
    HeapSort(Heap);

    int menor_num = -1;
    int i = 1;
    if (Heap[1] == Heap[n-1]) cout << menor_num;
    else {
        while(i <= n){
            int j = i + 1;
            while (j <= n && Heap[j] == Heap[i]) j++;
            int freq = j - i;
            if (freq == 1){
                menor_num = Heap[i];
                break;
            }
            i = j;
        }

        cout << menor_num;
    }
}