"""需要 Open Babel 3 的 Python 绑定。"""
from openbabel import pybel
mol = pybel.readstring("smi", "CC(C)Cc1ccc(cc1)C(C)C(O)=O")
print("formula:", mol.formula)
print(f"exact: {mol.exactmass:.6f}, average: {mol.molwt:.4f}")
print(f"exact - 206.28 = {mol.exactmass - 206.28:.6f}")
