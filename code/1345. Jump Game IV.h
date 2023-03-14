/*
Given an array of integers arr, you are initially positioned at the first index of the array.

In one step you can jump from index i to index:

i + 1 where: i + 1 < arr.length.
i - 1 where: i - 1 >= 0.
j where: arr[i] == arr[j] and i != j.
Return the minimum number of steps to reach the last index of the array.

Notice that you can not jump outside of the array at any time.

 

Example 1:

Input: arr = [100,-23,-23,404,100,23,23,23,3,404]
Output: 3
Explanation: You need three jumps from index 0 --> 4 --> 3 --> 9. Note that index 9 is the last index of the array.
Example 2:

Input: arr = [7]
Output: 0
Explanation: Start index is the last index. You do not need to jump.
Example 3:

Input: arr = [7,6,9,6,9,6,9,7]
Output: 1
Explanation: You can jump directly from index 0 to index 7 which is last index of the array.
 

Constraints:

1 <= arr.length <= 5 * 104
-108 <= arr[i] <= 108
*/

int minJumps(vector<int>& arr) {
    int n=arr.size();
    unordered_map<int, vector<int>> pos;
    for(int i=0;i<arr.size();i++){
        pos[arr[i]].push_back(i);
    }
    vector<int>visited(n,-1);
    visited[0]=0;
    queue<pair<int,int>> q;
    q.push({0,0});
    while(!q.empty()){
        auto cur=q.front();
        q.pop();
        int step=cur.first, idx=cur.second;
        if(idx==n-1) return step;
        if(idx>0 && visited[idx-1]==-1){
            q.push({step+1,idx-1});
            visited[idx-1]=step+1;
        }
        if(idx<n-1 && visited[idx+1]==-1){
            q.push({step+1,idx+1});
            visited[idx+1]=step+1;
        }
        for(const auto& i: pos[arr[idx]]){
            if(i!=idx && visited[i]==-1){
                q.push({step+1,i});
                visited[i]=step+1;
            }
        }
        // if don't erase, while most elements are equal. maybe n^2
        if(pos.count(arr[idx])){
            pos.erase(arr[idx]);
        }
    }
    return -1;
}
