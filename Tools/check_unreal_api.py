"""Vérification statique des scripts Scripts/Unreal/*.py contre un stub de l'API Python d'Unreal.

Usage :
    pip download --no-deps unreal-stub==0.3   (stub UE 5.6 publié sur PyPI, non redistribué ici)
    python Tools/check_unreal_api.py <chemin/vers/unreal.py du stub> [scripts...]

Contrôles :
  - chaque `unreal.Xxx` existe dans le stub ;
  - chaque `unreal.Classe.membre` existe (héritage résolu) ;
  - chaque nom passé à set_editor_property/get_editor_property est une propriété
    éditeur d'au moins une classe du stub (le type exact du receveur n'est pas connu) ;
  - les méthodes appelées sur des objets connus par annotation simple ne sont pas vérifiées.
Ce contrôle ne remplace pas une exécution dans l'éditeur : il attrape les fautes de nom.
"""
from __future__ import annotations

import ast
import re
import sys
from pathlib import Path


def index_stub(path):
    """Indexation ligne à ligne (le stub est trop volumineux pour ast.parse)."""
    src = Path(path).read_text(encoding='utf-8-sig')
    classes, bases, module_names = {}, {}, set()
    editor_props = set(re.findall(r"- ``([a-z0-9_]+)`` \(", src))
    current = None
    cls_re = re.compile(r'^class (\w+)(?:\(([^)]*)\))?:')
    for line in src.splitlines():
        m = cls_re.match(line)
        if m:
            current = m.group(1)
            classes[current] = set()
            bases[current] = [b.strip() for b in (m.group(2) or '').split(',') if b.strip()]
            module_names.add(current)
            continue
        m = re.match(r'^def (\w+)', line)
        if m:
            current = None
            module_names.add(m.group(1))
            continue
        m = re.match(r'^(\w+)\s*[:=]', line)
        if m:
            current = None
            module_names.add(m.group(1))
            continue
        if current:
            m = re.match(r'^    def (\w+)', line) or re.match(r'^    (\w+)\s*[:=]', line)
            if m:
                classes[current].add(m.group(1))
    return classes, bases, module_names, editor_props


def pythonize(name):
    """Approximation de la conversion UE : bEnableX -> enable_x, FocusBounds -> focus_bounds."""
    if re.match(r'^b[A-Z]', name):
        name = name[1:]
    name = re.sub(r'(?<=[a-z0-9])([A-Z])', r'_\1', name)
    name = re.sub(r'(?<=[A-Z])([A-Z][a-z])', r'_\1', name)
    return name.lower()


def project_properties(root):
    """Propriétés UPROPERTY des en-têtes C++ du projet, converties en noms Python."""
    props = set()
    for h in Path(root, 'Source').rglob('*.h'):
        lines = h.read_text(encoding='utf-8-sig').splitlines()
        for i, line in enumerate(lines):
            if 'UPROPERTY(' in line and i + 1 < len(lines):
                m = re.search(r'(\w+)\s*(?:=[^;]*)?;', lines[i + 1])
                if m:
                    props.add(pythonize(m.group(1)))
    return props


def all_members(cls, classes, bases, seen=None):
    seen = seen or set()
    if cls in seen or cls not in classes:
        return set()
    seen.add(cls)
    out = set(classes[cls])
    for b in bases.get(cls, []):
        out |= all_members(b, classes, bases, seen)
    return out


def check_file(path, classes, bases, module_names, editor_props):
    tree = ast.parse(Path(path).read_text(encoding='utf-8'))
    problems = []
    for node in ast.walk(tree):
        if isinstance(node, ast.Attribute) and isinstance(node.value, ast.Attribute) \
                and isinstance(node.value.value, ast.Name) and node.value.value.id == 'unreal':
            cls, member = node.value.attr, node.attr
            if cls in classes and member not in all_members(cls, classes, bases):
                problems.append((node.lineno, f'unreal.{cls}.{member} introuvable'))
        elif isinstance(node, ast.Attribute) and isinstance(node.value, ast.Name) and node.value.id == 'unreal':
            if node.attr not in module_names:
                problems.append((node.lineno, f'unreal.{node.attr} introuvable'))
        elif isinstance(node, ast.Call) and isinstance(node.func, ast.Attribute) \
                and node.func.attr in ('set_editor_property', 'get_editor_property') and node.args \
                and isinstance(node.args[0], ast.Constant) and isinstance(node.args[0].value, str):
            name = node.args[0].value
            if name not in editor_props:
                problems.append((node.lineno, f'propriété éditeur « {name} » inconnue du stub'))
    return problems


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    classes, bases, module_names, editor_props = index_stub(sys.argv[1])
    root = Path(__file__).resolve().parent.parent
    own = project_properties(root)
    editor_props |= own
    if '--list-own' in sys.argv:
        print(sorted(own))
        return 0
    scripts = sys.argv[2:] or sorted(str(p) for p in (Path(__file__).resolve().parent.parent / 'Scripts' / 'Unreal').glob('*.py'))
    total = 0
    for s in scripts:
        probs = check_file(s, classes, bases, module_names, editor_props)
        for line, msg in probs:
            print(f'{s}:{line}: {msg}')
        total += len(probs)
    print(f'{len(scripts)} fichier(s) vérifié(s), {total} problème(s).')
    return 1 if total else 0


if __name__ == '__main__':
    sys.exit(main())
