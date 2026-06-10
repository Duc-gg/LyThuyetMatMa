#include <iostream>
using namespace std;
int GCD(int a, int b) { // Giải thuật euclid
    int r = 0;
    a = abs(a);
    b = abs(b);
    while (b > 0) {
        r = a % b;
        a = b;
        b = r;
    }
    return a;
}

struct TestCase {
    int a;
    int b;
    int expected;
};

int main() {
    TestCase tests[] = {
        {18,28,2},
        {12,8,4},
        {100,25,25},
        {49,14,7},
        {21,14,7},
        {15,5,5},
        {27,9,9},
        {16,4,4},
        {81,27,27},
        {35,10,5},

        {17,29,1},
        {9,28,1},
        {35,64,1},

        {5,5,5},
        {10,10,10},

        {10,0,10},
        {0,10,10},

        {-12,8,4},
        {12,-8,4},

        {48,180,12},
        {270,192,6},

        {1000000,500000,500000},
        {123456,789012,12}
    };

    int n = sizeof(tests)/sizeof(tests[0]);

    for(int i=0;i<n;i++){

        int result = GCD(tests[i].a, tests[i].b);

        if(result == tests[i].expected){
            cout << "Test " << i+1 << " PASS\n";
        }
        else{
            cout << "Test " << i+1 << " FAIL ";
            cout << "(GCD(" << tests[i].a << "," << tests[i].b << ") = ";
            cout << result << ", expected " << tests[i].expected << ")\n";
        }
    }

    return 0;

}