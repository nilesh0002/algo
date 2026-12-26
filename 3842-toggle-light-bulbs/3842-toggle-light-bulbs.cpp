class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> counts(101,0);
        vector<int>res;
        for(auto b:bulbs){
            counts[b]++;
        }   
        for(int i=0;i<=100;i++){
            if(counts[i]%2==1){
                res.push_back(i);
            }
        }
        return res;
    }
};