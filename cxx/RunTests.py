import os
import subprocess

BinDir = os.path.join(os.path.dirname(__file__), "bin")
TestBins = sorted(
    F for F in os.listdir(BinDir)
    if F.startswith("test") and os.access(os.path.join(BinDir, F), os.X_OK)
)

if not TestBins:
    print("No test executables found in ./bin")
    exit(0)

Passed = 0
Failed = 0

for Name in TestBins:
    Path = os.path.join(BinDir, Name)
    print(f"--- {Name} ---")
    Result = subprocess.run([Path])
    if Result.returncode == 0:
        Passed += 1
    else:
        Failed += 1
    print()

Total = Passed + Failed
print(f"{Passed}/{Total} test executables exited cleanly.")
if Failed:
    exit(1)
