class Solution {
public:
    string resultingString(string s) {
        int n = s.size();

        stack<char> st;
        st.push(s[0]);

        for(int i = 1; i < n; i++) {
            if(!st.empty() && (abs(st.top() - s[i]) == 1 || abs(st.top() - s[i]) == 25)) st.pop();
            else st.push(s[i]);
        }

        string ans = "";
        while(!st.empty()) {
            ans += st.top();
            st.pop();
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }
};