class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n=nums.size();
        vector<long long>prefix;
        vector<long long>suffix;
        int index=-1;
        int mini=INT_MAX;
        long long sum=0;
        for(int i=0;i<n;i++){
            sum+=nums[i]; 
            prefix.push_back(sum); 
        }
        for(int i=0;i<n;i++){
            sum-=nums[i];
            suffix.push_back(sum);
        }
        for(int i=0;i<n;i++){
            int len1=i+1;
            int len2=n-i-1;
            int avg1=0;
            int avg2=0;
            if(len1!=0)
            avg1=prefix[i]/len1;
            if(len2!=0)
            avg2=suffix[i]/len2;
            int sum=abs(avg1-avg2);
            if(sum<mini){
                mini=sum;
                index=i;
            }
        }
        return index;
    }
};