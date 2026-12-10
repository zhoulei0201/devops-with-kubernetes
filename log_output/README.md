# Log Output

程式啟動時產生一個隨機 UUID，儲存在記憶體中，
每隔五秒輸出 Timestamp 及相同的 UUID。
## Build Docker Image
```bash
docker build -t log-output:1.1 .
```
## Run locally
```bash
docker run --rm log-output:1.1
```
## Deploy to Kubernetes
```bash
kubectl apply -f manifests/deployment.yaml
```
## View Logs

```bash
kubectl logs -f deployment/log-output
```

## Restart
```bash
kubectl rollout restart deployment/log-output
kubectl rollout status deployment/log-output
```
## Delete Deployment
```bash
kubectl delete -f manifests/deployment.yaml
```
## External access with Ingress

- 使用 Threading 保留每五秒輸出 Log 的功能。
- 使用 Python HTTPServer 提供 GET Endpoint。
- 使用 ClusterIP Service 與 Ingress 提供網路存取。

部署應用程式：

    kubectl apply -f manifests/

查看 Logs：

    kubectl logs -f deployment/log-output

瀏覽器開啟：http://localhost:8081

需事先設定 k3d 的 8081:80 Port Mapping，
並確保沒有其他 Ingress 使用相同的根路徑。

重新整理網頁時，Timestamp 會改變，
Random String 在同一個 Process 中維持不變。

## Shared Ingress

Exercise 1.9 新增 Ping-pong Application。

在 Repository 根目錄執行：

    kubectl delete ingress todo-app-ingress --ignore-not-found
    kubectl apply -f ping_pong/manifests/
    kubectl apply -f log_output/manifests/

Routing Rules:

- / → log-output-svc:2345
- /pingpong → ping-pong-svc:2345

兩個 Application 共用同一個 Ingress。
