#include <iostream>
#include <vector>

using namespace std;

int HoareParticion(vector<int> &arr, int l, int r)
{
    int p = arr[l], i = l, j = r + 1;

    do {
        do {
            i++;
        } while (!(arr[i] >= p || i >= r));

        do {
            j--;
        } while (!(arr[j] <= p));

        swap(arr[i], arr[j]);

    } while (!(i >= j));

    swap(arr[i], arr[j]);
    swap(arr[l], arr[j]);

    return j;
}

void Quicksort(vector<int> &arr, int l, int r)
{
    if (l < r){
        int s = HoareParticion(arr, l, r);
        int count_left = 0, count_right = 0;

        for (int i = l; i < s; i++) {
            count_left++;
        }
        for (int i = s+1; i <= r; i++) {
            count_right++;
        }
        cout << count_left << " " << count_right << "\n";

        Quicksort(arr, l, s-1);
        Quicksort(arr, s+1, r);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    vector<int> arr(n);

    for (int i = 0; i < n; i++){

        cin >> arr[i];
    }

    Quicksort(arr, 0, n-1);
}