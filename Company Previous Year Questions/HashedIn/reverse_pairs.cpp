#include <bits/stdc++.h>
using namespace std;

typedef vector<int> vi;
typedef vector<vi> vvi;
typedef map<int, int> mii;
typedef pair<int, int> pii;

#define forn(i, n) for (int i = 0; i < n; i++)
#define pb push_back

vi input_vector()
{
    int n;
    cin >> n;
    vi v(n);
    forn(i, n)
    {
        cin >> v[i];
    }
    return v;
}

void print_vi(vi &v)
{
    forn(i, v.size())
    {
        cout << v[i] << " ";
    }
    cout << "\n";
}

void print_pairs(vvi &pairs)
{
    for (vi &pair : pairs)
    {
        print_vi(pair);
    }
}

void get_v_froms_s(vi &v, string s)
{
    // "19 20 21 22 23" -> {19,20,21,22,23}
    string temp = "";
    for (char c : s)
    {
        if (c != ' ')
        {
            temp += c;
        }
        else
        {
            v.push_back(stoi(temp));
            temp = "";
        }
    }
    v.push_back(stoi(temp));
}

void merge(vi &v, int l, int r)
{
    vi temp(r - l + 1);
    int mid = l + (r - l) / 2;
    int i = l, j = mid + 1, k = 0;
    while (i <= mid && j <= r)
    {
        if (v[i] < v[j])
        {
            temp[k++] = v[i++];
        }
        else
        {
            temp[k++] = v[j++];
        }
    }
    while (i <= mid)
    {
        temp[k++] = v[i++];
    }
    while (j <= r)
    {
        temp[k++] = v[j++];
    }
    for (int k = l; k <= r; k++)
    {
        v[k] = temp[k - l];
    }
}

void merge_fill_pairs(vi &v, vvi &pairs, int l, int r)
{
    int mid = l + (r - l) / 2;
    // l--- mid, mid+1 ---- r done.
    int i, j;
    for (i = l, j = mid + 1; i <= mid && j <= r;)
    {
        if (3 * v[i] > v[j])
        {
            pairs.push_back({v[i], v[j]});
            j++;
        }
        else
        {
            i++;
            // fill_previous_pairs(v, pairs, i, j - 1, mid);
            for (int k = j - 1; k > mid; k--)
            {
                pairs.push_back({v[i], v[k]});
            }
        }
    }
    // below codes
    for (; i <= mid; i++)
    {
        for (int k = j - 1; k > mid; k--)
        {
            pairs.push_back({v[i], v[k]});
        }
    }
    merge(v, l, r);
    cout << l << "\t" << r << "\n";
    print_pairs(pairs);
    cout << "\n";
    // remove repetition
}

void get_pairs(vi &v, vvi &pairs, int l, int r)
{
    if (l >= r)
    {
        return;
    }
    int mid = l + (r - l) / 2;
    get_pairs(v, pairs, l, mid);
    get_pairs(v, pairs, mid + 1, r);
    merge_fill_pairs(v, pairs, l, r);
}

void solve()
{
    string s; // "1 2 3 4 5"
    getline(cin, s);
    vi v;
    get_v_froms_s(v, s);
    vvi pairs;
    get_pairs(v, pairs, 0, v.size() - 1);
    // print_vi(v);
    // print_pairs(pairs);
}

int main()
{
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }
}