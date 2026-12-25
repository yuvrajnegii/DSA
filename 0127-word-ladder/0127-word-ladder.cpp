
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        // Use unordered_set for O(1) average-time lookup instead.
        unordered_set<string> st(wordList.begin(), wordList.end());
        if(st.find(endWord) == st.end())
            return 0;
        int lvl = 1;
        queue<string> q;
        unordered_set<string> visited;
        q.push(beginWord);
        visited.insert(beginWord);
        while(!q.empty()) {
            int sz = q.size();
            for(int j = 0; j < sz; j++) {
                string word = q.front();
                q.pop();
                if(word == endWord)
                    return lvl;
                for(int i = 0; i < word.size(); i++) {
                    char org = word[i];
                    for(char ch = 'a'; ch <= 'z'; ch++) {
                        word[i] = ch;
                        if(st.find(word) != st.end()) {
                            if(visited.find(word) == visited.end()) {
                                q.push(word);
                                visited.insert(word);
                            }
                        }
                    }
                    word[i] = org;
                }
            }
            lvl++;
        }
        return 0;
    }
};


/*/brute force
   Using vector + find() performs O(N) linear search for every generated word.
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        if(find(wordList.begin(), wordList.end(), endWord) == wordList.end()) 
            return 0;
        int lvl=1;
        queue<string>q;
        vector<string>visited;
        q.push(beginWord);
        visited.push_back(q.front());
        while(!q.empty()){
            int sz=q.size();
            for(int i = 0;i < sz;i ++){
                string word=q.front();
                q.pop();
                if(word == endWord)
                    return lvl;
                for(int i = 0; i < word.size(); i++){
                    char org=word[i];
                    for(char ch='a';ch <='z';ch++){
                        word[i]=ch;
                        if(find(wordList.begin(), wordList.end(), word) != wordList.end()){
                            if(find(visited.begin(), visited.end(), word) == visited.end()){
                                q.push(word);
                                visited.push_back(word);
                            }
                        }
                    }
                    word[i]=org;
                }
            }
            lvl++;
        }
        return 0;
    }
};
/*/