package tutorial.algo.leetcode.lc202612;

import java.util.ArrayList;
import java.util.List;

public class Solution3435 {
    // 从 C++ 转写而来
    static private boolean dfs(int sub, List<List<Integer>> g, int u, int[] colors) {
        colors[u] = 1;
        for (int v : g.get(u)) {
            if ((sub >> v & 1) != 0) continue;
            if (colors[v] == 1 || colors[v] == 0 && dfs(sub, g, v, colors))
                return true;
        }
        colors[u] = 2;
        return false;
    }

    static private boolean has_cycle(int sub, List<List<Integer>> g) {
        int[] colors = new int[26];
        for (int i=0; i<26; i++) {
            if ((sub >> i & 1) == 0 && colors[i] == 0 && dfs(sub, g, i, colors))
                return true;
        }
        return false;
    }
    
    public List<List<Integer>> supersequences(String[] words) {
        int all_mask = 0;
        List<List<Integer>> ans = new ArrayList<>();
        List<List<Integer>> g = new ArrayList<>();
        for (int i = 0; i < 26; i++) {
            g.add(new ArrayList<>());
        }
        for (String w: words) {
            int x = w.charAt(0) - 'a', y = w.charAt(1) - 'a';
            all_mask |= 1 << x | 1 << y;
            g.get(x).add(y);
        }

        int sub = all_mask, mn_size = Integer.bitCount(all_mask);
        do {
            int size = Integer.bitCount(sub);
            if (size<=mn_size && !has_cycle(sub, g)) {
                List<Integer> record = new ArrayList<>(26);
                for (int i=0; i<26; i++)
                    record.add(i, ((all_mask >> i) & 1) + ((sub >> i) & 1));
                
                if (size == mn_size) ans.add(record);
                else {ans.clear(); ans.add(record); mn_size = size; }
            }
            sub = (sub - 1) & all_mask;
        } while (sub != all_mask);
        
        return ans;
    }
    
}
