# Persistent Storage

使用 Local Persistent Volume 讓 Ping-pong 和 Log Output 共享 Counter。

## 部署

    docker exec k3d-k3s-default-agent-0 mkdir -p /tmp/pingpong
    kubectl apply -f storage/
    kubectl apply -f ping_pong/manifests/
    kubectl apply -f log_output/manifests/

## 驗證

- Ping-pong 將 Counter 寫入 Persistent Volume。
- Log Output 透過同一個 PVC 讀取 Counter。
- 刪除 Ping-pong Pod 後，Counter 不會歸零。
