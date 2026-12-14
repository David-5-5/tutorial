import torch


# Q, K, V, output are tensors on the GPU
def solve(
    Q: torch.Tensor,
    K: torch.Tensor,
    V: torch.Tensor,
    output: torch.Tensor,
    N: int,
    d_model: int,
    h: int,
):
    dk = d_model//h
    Q_ = Q.reshape(N, h, dk).permute(1, 0, 2)
    K_ = K.reshape(N, h, dk).permute(1, 0, 2).transpose(1, 2)
    V_ = V.reshape(N, h, dk).permute(1, 0, 2)

    import math
    out = torch.softmax(Q_.matmul(K_) / math.sqrt(dk), dim=-1) @ V_
    print(out)
    output[:] = out.permute(1, 0, 2).reshape(Q.shape)

N, d_model, h = 2, 4, 2
Q = torch.tensor([[1.0, 0.0, 2.0, 3.0], [4.0, 5.0, 6.0, 7.0]])
K = torch.tensor([[1.0, 2.0, 3.0, 4.0], [5.0, 6.0, 7.0, 8.0]])
V = torch.tensor([[0.5, 1.0, 1.5, 2.0], [2.5, 3.0, 3.5, 4.0]])
output = torch.zeros(N, d_model)

solve(Q, K, V, output, N, d_model, h)
print(output)
