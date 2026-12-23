package tutorial.algo.leetcode.lc202612;

import java.util.ArrayList;
import java.util.List;

public class Solution3834 {
    public List<Long> mergeAdjacent(int[] nums) {
        // 两年多没写 Java 了
        List<Long> ans = new ArrayList<Long>();
        for (long v : nums) {
            while (!ans.isEmpty() && ans.getLast() == v)  {
                v += ans.getLast(); ans.removeLast();
            }
            ans.addLast(v);
        }
        return ans;
    }
}