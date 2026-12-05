
class Solution {
public:
    string resultingString(string s) {

        string st = "";

        for (char ch : s) {

            int n = st.size();

            if (n > 0) {
                char last = st[n - 1];

                if (abs(ch - last) == 1 ||
                    abs(ch - last) == 25) {

                    st.pop_back();
                    continue;
                }
            }

            st.push_back(ch);
        }

        return st;
    }
};
