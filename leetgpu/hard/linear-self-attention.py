import torch
import torch.nn.functional as F

# Q, K, V, output are tensors on the GPU
def solve(Q: torch.Tensor, K: torch.Tensor, V: torch.Tensor, output: torch.Tensor, M: int, d: int):
    phi_Q, phi_K = F.elu(Q)+1, F.elu(K)+1
    output[:] = phi_Q.matmul(phi_K.transpose(0, 1).matmul(V)) / phi_Q.matmul(phi_K.sum(dim=0)).unsqueeze(-1) 


M, d = 2, 4
Q = torch.tensor([[1.0, 0.0, 0.0, 0.0], [0.0, 1.0, 0.0, 0.0]])
K = torch.tensor([[1.0, 0.0, 0.0, 0.0], [0.0, 1.0, 0.0, 0.0]])
V = torch.tensor([[1.0, 2.0, 3.0, 4.0], [5.0, 6.0, 7.0, 8.0]])
output = torch.zeros(M, d)
solve(Q, K, V, output, M, d)
print(output)