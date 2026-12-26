import torch


# data_x, data_y, labels, initial_centroid_x,
# initial_centroid_y, final_centroid_x, final_centroid_y are tensors on the GPU
def solve(
    data_x: torch.Tensor,
    data_y: torch.Tensor,
    labels: torch.Tensor,
    initial_centroid_x: torch.Tensor,
    initial_centroid_y: torch.Tensor,
    final_centroid_x: torch.Tensor,
    final_centroid_y: torch.Tensor,
    sample_size: int,
    k: int,
    max_iterations: int,
):
    data_x = data_x.reshape(sample_size, 1)
    data_y = data_y.reshape(sample_size, 1)


    for _ in range(max_iterations):
        initial_centroid_x = initial_centroid_x.reshape(1, k)
        initial_centroid_y = initial_centroid_y.reshape(1, k)
        diff_x = data_x - initial_centroid_x
        diff_y = data_y - initial_centroid_y
        dist = (diff_x.pow(2) + diff_y.pow(2))
        labels[:] = dist.argmin(dim=1)
        counts = torch.zeros(k, 1, device=data_x.device)
        counts.scatter_add_(0, labels.unsqueeze(-1), torch.ones_like(data_x))

        tmp_center_x = torch.zeros(k, 1, device=data_x.device)
        tmp_center_y = torch.zeros(k, 1, device=data_x.device)

        tmp_center_x.scatter_add_(0, labels.unsqueeze(-1), data_x)
        tmp_center_y.scatter_add_(0, labels.unsqueeze(-1), data_y)
        
        # initial_centroid_x = tmp_center_x / counts.clamp(1)
        
        initial_centroid_x = torch.where(counts>0, tmp_center_x / counts.clamp(1), initial_centroid_x.reshape(k, 1))
        initial_centroid_y = torch.where(counts>0, tmp_center_x / counts.clamp(1), initial_centroid_y.reshape(k, 1))
        # initial_centroid_x = tmp_center_y / counts.clamp(1)
        # initial_centroid_y = tmp_center_y / counts.clamp(1)

    final_centroid_x[:] = initial_centroid_x.reshape(k, )
    final_centroid_y[:] = initial_centroid_y.reshape(k, )

sample_size, k, max_iterations = 4, 2, 10
data_x = torch.tensor([1.0, 2.0, 8.0, 9.0])
data_y = torch.tensor([1.0, 2.0, 8.0, 9.0])
initial_centroid_x = torch.tensor([1.0, 8.0])
initial_centroid_y = torch.tensor([1.0, 8.0])
labels = torch.zeros(sample_size, dtype=int)
final_centroid_x = torch.zeros(k, )
final_centroid_y = torch.zeros(k, )
solve(data_x, data_y, labels, initial_centroid_x, initial_centroid_y, final_centroid_x, final_centroid_y, sample_size, k, max_iterations)

print(labels)
print(final_centroid_x)
print(final_centroid_y)