import math
import torch


# partial_out, partial_lse, output are tensors on the GPU
def solve(
    partial_out: torch.Tensor,
    partial_lse: torch.Tensor,
    output: torch.Tensor,
    num_splits: int,
    num_heads: int,
    head_dim: int,
):
    m_h = partial_lse.max(dim=0).values
    e = torch.exp(partial_lse - m_h)
    w = e / e.sum(dim=0, keepdim=True)
    # output[:] = (partial_out * w[:,:,None]).sum(dim=0)
    output[:] = (partial_out * w.unsqueeze(2)).sum(dim=0)

num_splits, num_heads, head_dim = 2, 2, 2
partial_out = torch.tensor([[[1, 2], [4, 0]], [[3, 4], [0, 8]]])
partial_lse = torch.tensor([[0.0, math.log(3)], [0, 0]])
output = torch.zeros(2, 2)

solve(partial_out, partial_lse, output, num_splits, num_heads, head_dim)
print(output)