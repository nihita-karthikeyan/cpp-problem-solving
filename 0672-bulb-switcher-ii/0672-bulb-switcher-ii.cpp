class Solution {
public:
    int flipLights(int n, int presses) {
        // 0 presses means everything stays in its initial state
        if (presses == 0) return 1;
        
        // Only the first 3 bulbs determine the entire configuration
        if (n == 1) return 2;
        if (n == 2) return (presses == 1) ? 3 : 4;
        
        // For n >= 3:
        if (presses == 1) return 4;
        if (presses == 2) return 7;
        return 8;
    }
};
