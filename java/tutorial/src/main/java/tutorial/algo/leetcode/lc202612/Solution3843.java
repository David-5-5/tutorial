package tutorial.algo.leetcode.lc202612;

import java.util.HashMap;

public class Solution3843 {
    public int firstUniqueFreq(int[] nums) {
        HashMap<Integer, Integer> cnt = new HashMap<>(), freq = new HashMap<>();
        for (int x: nums) {
            // cnt.merge(x, 1, Integer::sum);
            cnt.put(x, cnt.getOrDefault(x, 0) + 1) ;
        }
        cnt.values().forEach((value) -> {
            freq.put(value, freq.getOrDefault(value, 0) + 1);
        });

        for (int x: nums) {
            if (freq.get(cnt.get(x)) == 1) return x;
        }
        return -1;
    }    
}
