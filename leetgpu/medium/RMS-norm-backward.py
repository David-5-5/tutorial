import torch


# x, weight, dy, dx, dweight are tensors on the GPU
def solve(
    x: torch.Tensor,
    weight: torch.Tensor,
    dy: torch.Tensor,
    dx: torch.Tensor,
    dweight: torch.Tensor,
    N: int,
    C: int,
    eps: float,
):
    r = torch.rsqrt(x.pow(2).sum(dim=1, keepdim=True)/C + eps)
    g = dy * weight.reshape(1, C)
    x_hat = x * r
    dx[:] = r * (g - x_hat * (g*x_hat).sum(dim=1, keepdim=True) / C)
    dweight[:] = (dy * x_hat).sum(dim=0)

# N, C, eps = 2, 4, 1e-5

# x = torch.tensor([[1.0, -1.0, 1.0, -1.0], [2.0, 0.0, 0.0, 0.0]])
# dy = torch.tensor([[1.0, 1.0, 1.0, 1.0], [1.0, 0.0, 0.0, 1.0]])
# weight = torch.tensor([1.0, 2.0, 0.5, 1.0])
# dx = torch.zeros(N, C)
# dweight = torch.zeros(C, )

N, C, eps = 1, 1, 1e-5

x = torch.tensor([[-0.2962779998779297]])
dy = torch.tensor([[-0.580955445766449]])
weight = torch.tensor([1.1719982624053955])
dx = torch.zeros(N, C)
dweight = torch.zeros(C, )

solve(x, weight, dy, dx, dweight, N, C, eps)
print(dx)
print(dweight)