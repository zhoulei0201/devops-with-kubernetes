# Ping-pong Application

使用 Python HTTPServer 實作 Request Counter。

每次收到 GET /pingpong 時，回傳目前的
Counter 並將 Counter 加一。

Counter 儲存在 Memory，程式重啟時會歸零。

## Docker Image

    zhoulei40/ping-pong:1.9

## Kubernetes 部署

在 Repository 根目錄執行：

    kubectl delete ingress todo-app-ingress --ignore-not-found
    kubectl apply -f ping_pong/manifests/
    kubectl apply -f log_output/manifests/

## 測試

需事先設定 k3d 的 8081:80 Port Mapping。

- Log Output: http://localhost:8081/
- Ping-pong: http://localhost:8081/pingpong

Ping-pong 與 Log Output 共用 Ingress，
透過不同的 HTTP Path 存取各自的 Service。
