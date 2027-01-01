#!/usr/bin/env python3
"""Build the complete practice-code index from local evidence and saved OJ tags."""

from __future__ import annotations

import collections
import importlib.util
import json
import re
from pathlib import Path
from urllib.parse import quote


TOOL_DIR = Path(__file__).resolve().parent
ROOT = TOOL_DIR.parents[1]
ARCHIVE = ROOT / "practices" / "code"
TEMPLATES = ROOT / "templates"
SNAPSHOT = TOOL_DIR / "练习题官方标签快照.json"
OUTPUT = ROOT / "docs" / "全量算法练习清单.md"
EXTENSIONS = {".cpp", ".c", ".py"}
CATEGORIES = [
    "图论", "树上问题", "字符串", "数据结构", "数学数论", "动态规划",
    "搜索与贪心", "离线分治", "基础技巧", "其他程序", "待人工核实",
]
TOP = {f"{i:02}_" + name: name for i, name in enumerate(CATEGORIES[:9], 1)}
ID_RE = re.compile(
    r"(?:P\d+|B\d+|CFGYM\d+[A-Z]\d*|CF\d+[A-Z]\d*|HDU\d+|POJ\d+|"
    r"LOJ\d+|UOJ\d+|QOJ\d+|UVA\d+|SP\d+|SPOJ_[A-Z0-9_]+|AT_[A-Z0-9_]+|"
    r"LC\d+|U\d+|NC_\d+_[A-Z0-9]+)", re.I
)
CF_CATEGORY = {
    "data structures": "数据结构", "trees": "树上问题", "dp": "动态规划",
    "dfs and similar": "搜索与贪心", "graphs": "图论", "binary search": "基础技巧",
    "divide and conquer": "基础技巧", "math": "数学数论", "dsu": "数据结构",
    "greedy": "搜索与贪心", "implementation": "基础技巧",
    "brute force": "搜索与贪心", "bitmasks": "基础技巧",
    "hashing": "字符串", "combinatorics": "数学数论", "sortings": "基础技巧",
    "shortest paths": "图论", "strings": "字符串", "probabilities": "数学数论",
    "constructive algorithms": "基础技巧", "number theory": "数学数论",
    "string suffix structures": "字符串", "2-sat": "图论", "games": "数学数论",
    "meet-in-the-middle": "搜索与贪心", "interactive": "基础技巧",
    "fft": "数学数论", "flows": "图论", "two pointers": "基础技巧",
    "geometry": "数学数论", "ternary search": "基础技巧", "matrices": "数学数论",
}
NAME_HINTS = [
    ("tarjan", "图论"), ("拓扑", "图论"), ("kmp", "字符串"),
    ("前缀树", "字符串"), ("哈希", "字符串"), ("线段树", "数据结构"),
    ("左偏树", "数据结构"), ("AVL", "数据结构"), ("数位dp", "动态规划"),
]
LEGACY_TOPICS = {
    "2sat": "图论", "基环树": "树上问题", "仙人掌树": "图论",
    "优化建图": "图论", "LCT": "树上问题",
}
# These exceptions have been checked against the local implementation, not inferred
# from a problem title. Leave the rest in the review section when evidence is thin.
CODE_CLASSIFICATION = {
    "CF1003F": ("字符串哈希、枚举、贪心", "字符串"),
    "CF1016B": ("KMP、前缀和", "字符串"),
    "CF1016E": ("计算几何、二分查找、前缀和", "数学数论"),
    "CF1029A": ("KMP、构造", "字符串"),
    "CF1056E": ("字符串哈希、枚举", "字符串"),
    "CF1059D": ("计算几何、二分答案", "数学数论"),
    "CF1137B": ("KMP、贪心", "字符串"),
    "CF1200E": ("字符串哈希、贪心", "字符串"),
    "CF1365G": ("交互题、位运算、构造", "基础技巧"),
    "CF1401E": ("扫描线、树状数组", "数学数论"),
    "CF1466G": ("KMP、动态规划", "字符串"),
    "CF166B": ("计算几何、二分查找", "数学数论"),
    "CF182D": ("KMP、最大公约数、枚举", "字符串"),
    "CF1902E": ("字典树、字符串哈希", "字符串"),
    "CF2132G": ("二维字符串哈希、枚举", "字符串"),
    "CF514C": ("字符串哈希、枚举", "字符串"),
    "CF526D": ("KMP", "字符串"),
    "CF580E": ("线段树、字符串哈希", "字符串"),
    "CF598C": ("计算几何、极角排序", "数学数论"),
    "CF631D": ("KMP", "字符串"),
    "CF727E": ("字符串哈希、枚举", "字符串"),
    "CF822E": ("动态规划、字符串哈希、二分查找", "字符串"),
    "CF825F": ("KMP、动态规划", "字符串"),
    "CF955D": ("KMP、枚举", "字符串"),
    "CF1163D": ("AC自动机、动态规划", "字符串"),
    "CF1202E": ("AC自动机", "字符串"),
    "CF1267I": ("交互题、贪心", "基础技巧"),
    "CF1327G": ("AC自动机、状态压缩动态规划", "字符串"),
    "CF1370F2": ("交互题、树上二分", "树上问题"),
    "CF1400F": ("AC自动机、动态规划", "字符串"),
    "CF1406E": ("交互题、筛法与分块", "数学数论"),
    "CF1437G": ("AC自动机、Fail树、树链剖分", "字符串"),
    "CF1451E2": ("交互题、位运算", "基础技巧"),
    "CF1617D2": ("交互题、构造", "基础技巧"),
    "CF163E": ("AC自动机、Fail树、线段树", "字符串"),
    "CF1666I": ("交互题、曼哈顿距离", "数学数论"),
    "CF1746E1": ("交互题、构造", "基础技巧"),
    "CF1765G": ("交互题、随机化", "基础技巧"),
    "CF1773H": ("交互题、二分查找", "基础技巧"),
    "CF1773I": ("交互题、高精度", "数学数论"),
    "CF1776I": ("交互题、计算几何", "数学数论"),
    "CF2049E": ("交互题、二分查找", "基础技巧"),
    "CF2073H": ("交互题、二分查找", "基础技巧"),
    "CF2129C3": ("交互题、二分与构造", "基础技巧"),
    "CF271D": ("字典树、字符串哈希", "字符串"),
    "CF547E": ("AC自动机、Fail树、离线查询", "字符串"),
    "CF696D": ("AC自动机、矩阵快速幂", "字符串"),
    "CF710F": ("AC自动机、二进制分组", "字符串"),
    "CF86C": ("AC自动机、动态规划", "字符串"),
    "CF963D": ("AC自动机、滑动窗口", "字符串"),
    "P10196": ("动态凸包", "数学数论"),
    "P13449": ("计算几何、分治", "数学数论"),
    "P5980": ("排序、贪心", "搜索与贪心"),
    "P7028": ("分块、凸包", "数据结构"),
    "P7164": ("分治、线段树、凸包", "离线分治"),
    "P7747": ("凸包、前缀和", "数学数论"),
    "P9521": ("凸包、贪心", "数学数论"),
    "AT_AGC010F": ("树上博弈、树形 DP", "树上问题"),
    "AT_ARC069D": ("2-SAT、线段树优化建图", "图论"),
    "B1649": ("网格 DFS", "搜索与贪心"),
    "B3367": ("单调队列", "数据结构"),
    "CFGYM103107A": ("线段树", "数据结构"),
    "FILE:1245D.cpp": ("最小生成树", "图论"),
    "FILE:480764.cpp": ("排序", "基础技巧"),
    "FILE:ATabc308.cpp": ("01 Trie", "数据结构"),
    "FILE:CCPCd.cpp": ("字符串哈希", "字符串"),
    "FILE:T3.cpp": ("二分答案", "基础技巧"),
    "FILE:at145c.cpp": ("组合计数", "数学数论"),
    "FILE:at2014c.cpp": ("莫队", "离线分治"),
    "FILE:at205E.cpp": ("组合计数", "数学数论"),
    "FILE:atarc065.cpp": ("图搜索、集合", "图论"),
    "FILE:t5.cpp": ("DFS 判树", "图论"),
    "FILE:t6.cpp": ("拓扑排序、DAG 动态规划", "图论"),
    "FILE:t9.cpp": ("Treap", "数据结构"),
    "FILE:第六章1.cpp": ("树的遍历", "树上问题"),
    "HDU1506": ("单调栈", "数据结构"),
    "HDU1521": ("生成函数", "数学数论"),
    "HDU2063": ("二分图匹配", "图论"),
    "HDU3549": ("最大流", "图论"),
    "LC851": ("拓扑排序", "图论"),
    "LC2050": ("拓扑排序、DAG 动态规划", "图论"),
    "LOJ101": ("最大流", "图论"),
    "LOJ116": ("有下界的网络流", "图论"),
    "LOJ117": ("有下界的网络流", "图论"),
    "P225": ("排序、贪心", "搜索与贪心"),
    "P1500": ("最小费用最大流", "图论"),
    "P1732": ("优先队列、贪心", "搜索与贪心"),
    "P1778": ("状态压缩 BFS", "搜索与贪心"),
    "P3156": ("数组查询", "基础技巧"),
    "P3444": ("状态动态规划", "动态规划"),
    "P3447": ("数位 DP", "动态规划"),
    "P3635": ("线性 DP", "动态规划"),
    "P3636": ("线性 DP", "动态规划"),
    "P3679": ("SOS DP、二分图匹配", "动态规划"),
    "P4475": ("KD Tree", "数据结构"),
    "P5098": ("曼哈顿距离变换", "基础技巧"),
    "P5186": ("单调队列", "数据结构"),
    "P6664": ("Link Cut Tree", "树上问题"),
    "P7245": ("最小费用最大流", "图论"),
    "P7947": ("线段树", "数据结构"),
    "P8048": ("莫队", "离线分治"),
    "P8311": ("贪心", "搜索与贪心"),
    "P8312": ("Bellman-Ford", "图论"),
    "P8475": ("树状数组、DFS 序", "树上问题"),
    "P9106": ("构造", "基础技巧"),
    "P9173": ("线性 DP", "动态规划"),
    "P10349": ("前缀和", "基础技巧"),
    "P10575": ("固定输出", "基础技巧"),
    "P12300": ("区间 DP", "动态规划"),
    "CF1746E": ("随机哈希、树状数组", "数据结构"),
    "P13556": ("并查集、生成树", "图论"),
    "SP18185": ("分块", "数据结构"),
    "SP20644": ("莫队", "离线分治"),
    "SPOJ_DYNALCA": ("Link Cut Tree", "树上问题"),
    "SPOJ_GSS3": ("线段树", "数据结构"),
    "UVA1391": ("2-SAT", "图论"),
    "UVA1464": ("圆方树、LCA", "图论"),
    "UVA11526": ("整除分块", "数学数论"),
}
CF_TAG_PRIORITY = [
    "2-sat", "flows", "shortest paths", "dsu", "fft", "string suffix structures",
    "hashing", "trees", "strings", "dp", "graphs", "data structures",
    "divide and conquer", "number theory", "combinatorics", "geometry",
    "greedy", "binary search", "two pointers", "bitmasks", "dfs and similar",
    "sortings", "math", "implementation", "brute force",
]


def load_old_index():
    script = TOOL_DIR / "_build_algorithm_practice_list.py"
    spec = importlib.util.spec_from_file_location("curated_index", script)
    module = importlib.util.module_from_spec(spec)
    assert spec.loader
    spec.loader.exec_module(module)
    return module


def file_id(path: Path) -> str | None:
    stem = re.sub(r"_\d+$", "", path.stem)
    match = ID_RE.fullmatch(stem)
    return match.group(0).upper() if match else None


def file_link(path: Path) -> str:
    return f"[{path.name}](../{quote(path.relative_to(ROOT).as_posix(), safe='/')})"


def sort_key(problem: str) -> tuple[str, int, str]:
    match = re.match(r"([A-Z_]+)(\d+)(.*)", problem)
    return (match[1], int(match[2]), match[3]) if match else (problem, 0, "")


def luogu_tag_info(ids: list[int], definitions: dict) -> list[tuple[str, str, int]]:
    """Return only the most specific tags, with category and taxonomy depth."""
    present = {str(x) for x in ids if str(x) in definitions}
    ancestors: dict[str, list[str]] = {}
    for tag in present:
        chain = [tag]
        while True:
            parent = definitions[chain[-1]].get("parent")
            if parent is None or str(parent) not in definitions or str(parent) in chain:
                break
            chain.append(str(parent))
        ancestors[tag] = chain
    non_leaves = {parent for chain in ancestors.values() for parent in chain[1:]}
    result = []
    for tag in present - non_leaves:
        chain = ancestors[tag]
        root = int(chain[-1])
        ints = {int(x) for x in chain}
        if root in (11, 44):
            category = "数据结构"
        elif root in (3, 146):
            category = "动态规划"
        elif root == 2:
            category = "字符串"
        elif root == 6:
            category = "图论"
        elif root == 230:
            category = "树上问题"
        elif root == 4:
            category = "搜索与贪心"
        elif root in (5, 8, 13, 69, 72, 246, 252, 266, 271, 278):
            category = "数学数论"
        elif root == 110:
            category = "搜索与贪心" if 7 in ints else "基础技巧"
        elif root == 308:
            if ints & {41, 371, 446, 447}:
                category = "离线分治"
            elif 524 in ints:
                category = "搜索与贪心"
            elif ints & {9, 214, 368}:
                category = "数据结构"
            elif 10 in ints:
                category = "数学数论"
            else:
                category = "基础技巧"
        elif root == 467:
            category = "图论" if 471 in ints else "数学数论"
        else:
            category = "基础技巧"
        result.append((definitions[tag]["name"], category, len(chain)))
    return sorted(result, key=lambda item: (-item[2], CATEGORIES.index(item[1]), item[0]))


def source_link(problem: str, confirmed: str | None, snapshot: dict) -> str | None:
    if problem in {"P225", "CF1746E"}:
        return None  # The stored link does not resolve in the official problem list.
    if confirmed:
        return confirmed
    if problem in snapshot["luogu"] and problem.startswith(("P", "B", "SP")):
        return "https://www.luogu.com.cn/problem/" + problem
    if problem in snapshot["codeforces"]:
        match = re.fullmatch(r"CF(\d+)([A-Z]\d*)", problem)
        if match:
            return f"https://codeforces.com/problemset/problem/{match[1]}/{match[2]}"
    return None


def main() -> None:
    from _preview_practice_archive import scan_archive

    old_index = load_old_index()
    snapshot = json.loads(SNAPSHOT.read_text(encoding="utf-8"))
    definitions = snapshot["tag_defs"]
    records = collections.defaultdict(lambda: {"archive": [], "templates": [], "topics": [], "urls": [], "notes": []})
    archive_entries = scan_archive(ARCHIVE)

    for entry in archive_entries:
        path = ARCHIVE / entry.source
        name_id = file_id(path)
        key = entry.problem or name_id or "FILE:" + entry.source
        if name_id and re.fullmatch(r"LC\d+", name_id) and entry.platform == "LeetCode":
            key = name_id
        item = records[key]
        item["archive"].append(path)
        if entry.link:
            item["urls"].append(entry.link)
        if entry.review:
            item["notes"].append(entry.review)
        if entry.implementation_status:
            item["notes"].append(f"`{path.name}`：{entry.implementation_status}")

    for path in sorted(p for p in TEMPLATES.rglob("*") if p.suffix.lower() in EXTENSIONS):
        identified, _ = old_index.identify(path)
        if not identified:
            continue  # Generic templates and the existing candidate list remain separate.
        problem, url = identified
        item = records[problem]
        item["templates"].append(path)
        item["urls"].append(url)
        parts = path.relative_to(TEMPLATES).parts
        category = TOP.get(parts[0])
        topic = " / ".join(parts[1:-1]) or "综合"
        if category:
            item["topics"].append((category, topic))
        else:
            item["topics"].append((LEGACY_TOPICS.get(parts[1], "历史模板区"), topic))

    grouped = collections.defaultdict(list)
    evidence_counts = collections.Counter()
    review_files = 0
    for problem, item in records.items():
        topics = sorted(set(item["topics"]), key=lambda x: (CATEGORIES.index(x[0]) if x[0] in CATEGORIES else 99, x[1]))
        official = snapshot["luogu"].get(problem)
        cf = snapshot["codeforces"].get(problem)
        tags = luogu_tag_info(official["tags"], definitions) if official else []
        cf_tags = cf["tags"] if cf else []
        template_topics = [x for x in topics if x[0] in CATEGORIES]
        if template_topics:
            category, knowledge = template_topics[0]
            evidence = "templates 目录"
        elif problem in CODE_CLASSIFICATION:
            knowledge, category = CODE_CLASSIFICATION[problem]
            evidence = "本仓库代码/注释"
        elif tags:
            knowledge, category, _ = tags[0]
            evidence = "洛谷题目标签"
        elif cf_tags:
            known = [(x, CF_CATEGORY[x]) for x in cf_tags if x in CF_CATEGORY]
            if known:
                # More specific labels take precedence over generic implementation tags.
                known.sort(key=lambda x: (CF_TAG_PRIORITY.index(x[0]) if x[0] in CF_TAG_PRIORITY else len(CF_TAG_PRIORITY), x[0]))
                knowledge, category = known[0]
                evidence = "Codeforces 题目标签"
            else:
                category, knowledge, evidence = "待人工核实", "—", "标签无法映射"
        else:
            hint = next(((word, cat) for word, cat in NAME_HINTS if word.lower() in problem.lower() or any(word.lower() in p.stem.lower() for p in item["archive"])), None)
            if hint:
                knowledge, category = hint
                evidence = "文件名中的算法名称"
            else:
                category, knowledge, evidence = "待人工核实", "—", "缺少可靠算法归属"
        if item["notes"] and category == "待人工核实":
            knowledge = "；".join(sorted(set(item["notes"])))
        if category == "待人工核实":
            review_files += len(item["archive"])
        evidence_counts[evidence] += 1
        url = source_link(problem, next(iter(item["urls"]), None), snapshot)
        official_tags = [x[0] for x in tags] if tags else cf_tags
        grouped[category].append({
            "id": problem, "knowledge": knowledge, "official_tags": official_tags,
            "archive": sorted(set(item["archive"])), "templates": sorted(set(item["templates"])),
            "topics": topics, "url": url, "evidence": evidence,
            "notes": sorted(set(item["notes"])),
        })

    topic_groups = {}
    for category in CATEGORIES:
        by_knowledge = collections.defaultdict(list)
        for entry in grouped[category]:
            by_knowledge[entry["knowledge"]].append(entry)
        topic_groups[category] = sorted(by_knowledge.items(), key=lambda pair: (-len(pair[1]), pair[0]))

    lines = [
        "# 全量算法练习清单", "",
        f"按当前仓库生成，覆盖 `practices/code` 的 **{len(archive_entries)} 份练习代码**，连同 `templates` 中已能确认题号的练习实现，共 **{len(records)} 个题目或待核实文件组**。同题多语言、多版本合并在一行。",
        "",
        "按 `templates` 的专题和题库标签归类。想按源码实际用到的算法找题，可打开[算法标签题单](按算法标签练习.md)。题库标签来源见[数据快照](../tools/practice-index/练习题官方标签快照.json)。",
        "",
        "归档练习的评分和来源见源码文件头。尺度与来源含义见[难度评分说明](../practices/code/README.md#难度评分)。",
        "",
        "结合模板学习可以看[专题题单](算法学习题单.md)。此表按主要知识点分组，同时列出其他题库标签。", "",
        "## 分类导航", "",
    ]
    for category_index, category in enumerate(CATEGORIES, 1):
        if grouped[category]:
            lines.append(f"- [{category}](#category-{category_index:02d})：{len(grouped[category])} 项")
    lines.extend(["", "## 知识点目录", "", "展开大类后可直接跳到对应的知识点题目表。", ""])
    for category_index, category in enumerate(CATEGORIES, 1):
        if not grouped[category]:
            continue
        lines.extend(["<details>", f"<summary>{category}（{len(grouped[category])} 项，{len(topic_groups[category])} 个知识点）</summary>", "", f"- [查看全部{category}题目](#category-{category_index:02d})"])
        for topic_index, (knowledge, subset) in enumerate(topic_groups[category], 1):
            lines.append(f"- [{knowledge}（{len(subset)}）](#topic-{category_index:02d}-{topic_index:03d})")
        lines.extend(["", "</details>", ""])
    lines.extend(["## 分类列表", ""])
    for category_index, category in enumerate(CATEGORIES, 1):
        entries = grouped[category]
        if not entries:
            continue
        lines.extend([f'<a id="category-{category_index:02d}"></a>', f"### {category}", ""])
        for topic_index, (knowledge, subset) in enumerate(topic_groups[category], 1):
            lines.extend([
                f'<a id="topic-{category_index:02d}-{topic_index:03d}"></a>',
                f"#### {knowledge}（{len(subset)}）", "",
                "| 题号 / 文件 | 官方题目标签 | 练习代码 | templates 代码 | 归类依据 | 备注 |",
                "| --- | --- | --- | --- | --- | --- |",
            ])
            for entry in sorted(subset, key=lambda item: sort_key(item["id"])):
                label = entry["id"] if not entry["id"].startswith("FILE:") else entry["id"][5:]
                label = f"[{label}]({entry['url']})" if entry["url"] else label
                archive_cell = "、".join(file_link(p) for p in entry["archive"]) or "—"
                template_cell = "、".join(file_link(p) for p in entry["templates"]) or "—"
                tag_cell = "、".join(entry["official_tags"]) or "—"
                note_cell = "；".join(entry["notes"]).replace("|", "\\|") or "—"
                lines.append(f"| {label} | {tag_cell} | {archive_cell} | {template_cell} | {entry['evidence']} | {note_cell} |")
            lines.append("")
    OUTPUT.write_text("\n".join(lines), encoding="utf-8")
    all_archive = [p for group in grouped.values() for item in group for p in item["archive"]]
    expected_archive = {ARCHIVE / entry.source for entry in archive_entries}
    assert len(all_archive) == len(expected_archive) and set(all_archive) == expected_archive
    print("archive_files", len(archive_entries))
    print("problem_or_review_groups", len(records))
    print("categories", {key: len(grouped[key]) for key in CATEGORIES})
    print("evidence", dict(evidence_counts))
    print("review_files", review_files)
    print("output_bytes", OUTPUT.stat().st_size)


if __name__ == "__main__":
    main()
