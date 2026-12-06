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