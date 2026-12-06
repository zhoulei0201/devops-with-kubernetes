docker run --rm log-output:1.1

## Deploy to Kubernetes
```bash
kubectl create deployment log-output --image=zhoulei40/log-output:1.1
```
## View logs
```bash
kubectl logs -f deployment/log-output
```