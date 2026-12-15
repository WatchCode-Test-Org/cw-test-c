# Planted findings: cw-test-c

65 findings were put in this repo on purpose. CodeWatch should report every one of them. Same data for scripts: `expected-findings.json`.

| Type | Planted |
|---|---|
| SAST | 13 |
| SCA | 4 |
| CBOM | 12 |
| AI-BOM | 9 |
| IaC | 16 |
| Secrets | 11 |

## SAST: flaws in the code

| # | CWE | Finding | Location |
|---|---|---|---|
| sast-01 | CWE-121 | Stack buffer overflow | `src/main.c:9` |
| sast-02 | CWE-134 | Format string | `src/main.c:10` |
| sast-03 | CWE-78 | OS command injection | `src/main.c:22` |
| sast-04 | CWE-125 | Out-of-bounds read | `src/main.c:27` |
| sast-05 | CWE-416 | Use after free | `src/main.c:35` |
| sast-06 | CWE-415 | Double free | `src/main.c:41` |
| sast-07 | CWE-476 | NULL pointer dereference | `src/main.c:46` |
| sast-08 | CWE-457 | Uninitialized variable | `src/main.c:51` |
| sast-09 | CWE-775 | File handle never closed | `src/main.c:57` |
| sast-10 | CWE-337 | Predictable random seed | `src/main.c:61` |
| sast-11 | CWE-122 | Heap buffer overflow | `src/session.cpp:11` |
| sast-12 | CWE-762 | Mismatched new[] and delete | `src/session.cpp:13` |
| sast-13 | CWE-562 | Pointer to a destroyed local | `src/session.cpp:22` |

## SCA: vulnerable dependencies

| # | Package | CVE | Location |
|---|---|---|---|
| sca-01 | openssl 1.1.1k | CVE-2021-3711 | `conanfile.txt` |
| sca-02 | zlib 1.2.11 | CVE-2018-25032 | `conanfile.txt` |
| sca-03 | expat 2.4.1 | CVE-2022-22822 | `conanfile.txt` |
| sca-04 | libcurl 7.80.0 | CVE-2022-22576 | `conanfile.txt` |

## CBOM: cryptography in use

| # | Asset | Location |
|---|---|---|
| cbom-01 | AES-256-GCM | `src/crypto_use.c:9` |
| cbom-02 | 3DES-CBC | `src/crypto_use.c:16` |
| cbom-03 | AES-128-ECB | `src/crypto_use.c:17` |
| cbom-04 | MD5 | `src/crypto_use.c:18` |
| cbom-05 | SHA-1 | `src/crypto_use.c:19` |
| cbom-06 | RSA-1024 | `src/crypto_use.c:21` |
| cbom-07 | HMAC-SHA-256 | `src/crypto_use.c:29` |
| cbom-08 | RSA-2048 certificate | `qa-fixtures/crypto/certs/server.crt` |
| cbom-09 | RSA-1024 certificate signed with SHA-1 | `qa-fixtures/crypto/certs/weak.crt` |
| cbom-10 | RSA-2048 private key | `qa-fixtures/crypto/certs/server.key` |
| cbom-11 | RSA-1024 private key | `qa-fixtures/crypto/certs/weak.key` |
| cbom-12 | EC-P-256 private key | `qa-fixtures/crypto/certs/ec.key` |

## AI-BOM: AI in use

| # | Kind | Asset | Location |
|---|---|---|---|
| aibom-01 | Model | tiny-qa.gguf | `qa-fixtures/ai/ai_use.cpp:11` |
| aibom-02 | Model | classifier.onnx | `qa-fixtures/ai/ai_use.cpp:15` |
| aibom-03 | Model | gpt-4o-mini | `qa-fixtures/ai/ai_use.cpp:19` |
| aibom-04 | Model | claude-sonnet-4-5 | `qa-fixtures/ai/ai_use.cpp:25` |
| aibom-05 | AI service | OpenAI API | `qa-fixtures/ai/ai_use.cpp:21` |
| aibom-06 | Library | onnxruntime 1.18.1 | `qa-fixtures/ai/ai_use.cpp:3` |
| aibom-07 | Library | llama-cpp b6565 | `qa-fixtures/ai/ai_use.cpp:5` |
| aibom-08 | MCP server | @modelcontextprotocol/server-github | `qa-fixtures/ai/.mcp.json:3` |
| aibom-09 | MCP server | docs | `qa-fixtures/ai/.mcp.json:8` |

## IaC: misconfigurations

| # | CodeWatch rule | Finding | Location |
|---|---|---|---|
| iac-01 | CW-IAC-AWS-24 | SSH open to the internet | `qa-fixtures/iac/main.tf:2` |
| iac-02 | CW-IAC-AWS-20 | Public S3 bucket | `qa-fixtures/iac/main.tf:12` |
| iac-03 | CW-IAC-AWS-17 | Publicly accessible database | `qa-fixtures/iac/main.tf:21` |
| iac-04 | CW-IAC-AWS-16 | Unencrypted database | `qa-fixtures/iac/main.tf:21` |
| iac-05 | CW-IAC-AWS-3 | Unencrypted volume | `qa-fixtures/iac/main.tf:29` |
| iac-06 | CW-IAC-AWS-62 | IAM policy allows everything | `qa-fixtures/iac/main.tf:35` |
| iac-07 | CW-IAC-K8S-16 | Privileged container | `qa-fixtures/iac/deployment.yaml:2` |
| iac-08 | CW-IAC-K8S-17 | Shares the host PID namespace | `qa-fixtures/iac/deployment.yaml:2` |
| iac-09 | CW-IAC-K8S-19 | Shares the host network | `qa-fixtures/iac/deployment.yaml:2` |
| iac-10 | CW-IAC-K8S-20 | Privilege escalation allowed | `qa-fixtures/iac/deployment.yaml:2` |
| iac-11 | CW-IAC-K8S-23 | Container runs as root | `qa-fixtures/iac/deployment.yaml:2` |
| iac-12 | CW-IAC-K8S-14 | Image uses the latest tag | `qa-fixtures/iac/deployment.yaml:2` |
| iac-13 | CW-IAC-DOCKER-7 | Base image uses the latest tag | `qa-fixtures/iac/Dockerfile:2` |
| iac-14 | CW-IAC-DOCKER-4 | ADD instead of COPY | `qa-fixtures/iac/Dockerfile:3` |
| iac-15 | CW-IAC-DOCKER-1 | SSH port exposed | `qa-fixtures/iac/Dockerfile:4` |
| iac-16 | CW-IAC-DOCKER-3 | Image runs as root | `qa-fixtures/iac/Dockerfile:1` |

## Secrets (all fake)

| # | Finding | Where | Location |
|---|---|---|---|
| secrets-01 | AWS access key ID | Current files | `qa-fixtures/secrets/app.env:2` |
| secrets-02 | AWS secret access key | Current files | `qa-fixtures/secrets/app.env:3` |
| secrets-03 | GitHub token | Current files | `qa-fixtures/secrets/app.env:4` |
| secrets-04 | Stripe key | Current files | `qa-fixtures/secrets/app.env:5` |
| secrets-05 | Slack webhook | Current files | `qa-fixtures/secrets/settings.yaml:2` |
| secrets-06 | Generic API key | Current files | `qa-fixtures/secrets/settings.yaml:3` |
| secrets-07 | Database password in a connection URL | Current files | `qa-fixtures/secrets/settings.yaml:4` |
| secrets-08 | Private key file | Current files | `qa-fixtures/crypto/certs/server.key:1` |
| secrets-09 | Private key file | Current files | `qa-fixtures/crypto/certs/weak.key:1` |
| secrets-10 | Private key file | Current files | `qa-fixtures/crypto/certs/ec.key:1` |
| secrets-11 | GitLab token, deleted but still in Git history | Git history only | `qa-fixtures/secrets/old-deploy.env:1` |

## Must not be reported

Safe code next to the flaws. A finding here is a false positive.

- `src/main.c:15`: Bounded copy (not CWE-121)
- `src/session.cpp:28`: Memory owned by a smart pointer (not CWE-401)
- `qa-fixtures/secrets/app.env:6`: Placeholder, not a secret
- `qa-fixtures/ai/ai_use.cpp:7`: Model name in a comment (not AI)
- `qa-fixtures/ai/ai_use.cpp:8`: A printer model, not an AI model (not AI)

## What else a scan shows

- One planted file can trigger more than one rule. The IaC files, for example, also trigger best-practice checks that are not listed here.
- A vulnerable package usually has more CVEs than the one listed.
