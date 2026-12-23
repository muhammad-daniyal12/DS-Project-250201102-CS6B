import csv
import os
from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import mm
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle,
    Image, PageBreak, KeepTogether
)

ROOT = os.getcwd()
REPORT = os.path.join(ROOT, "report")
PDF = os.path.join(REPORT, "NetSentinel_Report.pdf")
CSV_FILE = os.path.join(ROOT, "benchmarks", "results.csv")
PLOTS = os.path.join(ROOT, "benchmarks", "plots")

styles = getSampleStyleSheet()
styles.add(ParagraphStyle(
    name="CoverTitle", parent=styles["Title"],
    fontSize=23, leading=28, alignment=TA_CENTER, spaceAfter=12
))
styles.add(ParagraphStyle(
    name="SubTitle", parent=styles["Normal"],
    fontSize=11, leading=16, alignment=TA_CENTER
))
styles.add(ParagraphStyle(
    name="Section", parent=styles["Heading1"],
    fontSize=13, leading=16, spaceBefore=5, spaceAfter=7
))
styles.add(ParagraphStyle(
    name="SmallBody", parent=styles["BodyText"],
    fontSize=8.5, leading=11, spaceAfter=5
))
styles.add(ParagraphStyle(
    name="SmallHeading", parent=styles["Heading2"],
    fontSize=10, leading=12, spaceBefore=5, spaceAfter=4
))
styles.add(ParagraphStyle(
    name="Tiny", parent=styles["BodyText"],
    fontSize=7, leading=9
))

doc = SimpleDocTemplate(
    PDF, pagesize=A4,
    rightMargin=16*mm, leftMargin=16*mm,
    topMargin=14*mm, bottomMargin=14*mm
)

story = []

def heading(text):
    story.append(Paragraph(text, styles["Section"]))

def para(text):
    story.append(Paragraph(text, styles["SmallBody"]))

def sub(text):
    story.append(Paragraph(text, styles["SmallHeading"]))

def add_plot(filename, caption):
    path = os.path.join(PLOTS, filename)
    if not os.path.isfile(path):
        raise FileNotFoundError("Missing plot: " + path)
    img = Image(path)
    img._restrictSize(170*mm, 30*mm)
    story.append(KeepTogether([
        Paragraph(caption, styles["SmallHeading"]),
        img,
        Spacer(1, 2*mm)
    ]))

# PAGE 1: Title and problem formulation
story.append(Spacer(1, 22*mm))
story.append(Paragraph("NETSENTINEL", styles["CoverTitle"]))
story.append(Paragraph(
    "Large-Scale Network Congestion Hotspot Detection and "
    "Infrastructure Failure Analytics Engine", styles["SubTitle"]
))
story.append(Spacer(1, 12*mm))
story.append(Paragraph("DATA STRUCTURES SEMESTER PROJECT", styles["SubTitle"]))
story.append(Spacer(1, 15*mm))

cover_data = [
    ["Student", "Muhammad Daniyal"],
    ["Registration Number", "250201102"],
    ["Section", "CS6B"],
    ["Program", "BS Computer Science"],
    ["Institute", "Institute of Space Technology, Islamabad"],
    ["Course", "209111 - Data Structures"],
    ["Semester", "Fall 2026"]
]
t = Table(cover_data, colWidths=[48*mm, 105*mm])
t.setStyle(TableStyle([
    ("GRID", (0,0), (-1,-1), 0.4, colors.grey),
    ("BACKGROUND", (0,0), (0,-1), colors.whitesmoke),
    ("FONTNAME", (0,0), (0,-1), "Helvetica-Bold"),
    ("FONTSIZE", (0,0), (-1,-1), 9),
    ("PADDING", (0,0), (-1,-1), 7),
    ("VALIGN", (0,0), (-1,-1), "MIDDLE")
]))
story.append(t)
story.append(Spacer(1, 12*mm))

heading("1. Problem Formulation")
para(
    "Large networks generate events involving traffic volume, latency, "
    "packet counts, and infrastructure failures. Efficiently identifying "
    "important events requires suitable data structures."
)
para(
    "NetSentinel is a C++ analytics engine comparing three manually "
    "implemented structures: an Unsorted Dynamic Array, an AVL Tree "
    "indexed by event ID, and a Binary Max Heap ordered by severity."
)
para(
    "The system supports insertion, searching by event ID, severity "
    "updates, deletion of resolved events, highest-priority retrieval, "
    "and Top-K retrieval from the Max Heap."
)
para(
    '<b>GitHub repository:</b> '
    'https://github.com/muhammad-daniyal12/'
    'DS-Project-250201102-CS6B'
)

# PAGE 2: Complexity and architecture
heading("2. Theoretical Complexity Analysis")

complexity = [
    ["Operation", "Dynamic Array", "AVL Tree", "Max Heap"],
    ["Insertion", "O(n)*", "O(log n)", "O(log n)"],
    ["Search by ID", "O(n)", "O(log n)", "O(n)"],
    ["Update by ID", "O(n)", "O(log n)", "O(n)"],
    ["Delete by ID", "O(n)", "O(log n)", "O(n)"],
    ["Highest Priority", "O(n)", "O(n)", "O(1)"],
    ["Space", "O(n)", "O(n)", "O(n)"]
]
t = Table(complexity, colWidths=[38*mm, 39*mm, 37*mm, 37*mm])
t.setStyle(TableStyle([
    ("BACKGROUND", (0,0), (-1,0), colors.HexColor("#263b53")),
    ("TEXTCOLOR", (0,0), (-1,0), colors.white),
    ("GRID", (0,0), (-1,-1), 0.4, colors.grey),
    ("FONTNAME", (0,0), (-1,0), "Helvetica-Bold"),
    ("FONTSIZE", (0,0), (-1,-1), 7.5),
    ("PADDING", (0,0), (-1,-1), 5),
    ("VALIGN", (0,0), (-1,-1), "MIDDLE")
]))
story.append(t)
para(
    "*Dynamic Array insertion with duplicate checking is O(n); "
    "insertion when uniqueness is already guaranteed is amortized O(1). "
    "Heap operations by arbitrary ID require linear search before repair."
)

heading("3. System Architecture and Implementation Details")
sub("Dynamic Array")
para(
    "Stores events in contiguous dynamically allocated memory. It "
    "supports resizing, searching, updating, deletion by shifting "
    "subsequent elements, and priority retrieval through a linear scan."
)
sub("AVL Tree")
para(
    "Stores events ordered by event ID. Height balancing through "
    "rotations maintains logarithmic search, insertion, update, and "
    "deletion. Highest-priority retrieval requires traversal."
)
sub("Binary Max Heap")
para(
    "Maintains the highest-severity event at the root. Insertion and "
    "heap repair use sift-up and sift-down. Searching for an arbitrary "
    "event ID is linear."
)
sub("Dataset and validation")
para(
    "The synthetic CSV dataset contains 100,000 records. Each record "
    "includes event ID, source and destination IP addresses, network "
    "node ID, packet count, traffic volume, latency, failure count, "
    "severity score, and timestamp. The reported validation found "
    "100,000 unique IDs and zero invalid records."
)
para(
    "Correctness testing: 45 passed and 0 failed. A separate mixed "
    "workload completed 10,000 operations per structure, consisting "
    "of 2,000 searches, 2,000 updates, 2,000 deletions, 2,000 insertions, "
    "and 2,000 priority queries."
)

# PAGE 3: Experimental setup and CSV results
story.append(PageBreak())
heading("4. Experimental Setup and Empirical Benchmarks")
para(
    "The program was compiled using GCC (MinGW.org) 6.3.0 with C++17 "
    "and optimization enabled (-O2). Timing used the Windows "
    "QueryPerformanceCounter API. The computer used for this run was "
    "a Lenovo V14 G3 IAP with an Intel Core i5-1235U processor, "
    "8 GB RAM, and Windows 11."
)
para(
    "Dataset sizes were 10,000, 25,000, 50,000, and 100,000 records. "
    "Each benchmark configuration used five repetitions. Insertion "
    "timed its insertion batch; search, update, and deletion each "
    "measured 1,000 operations; priority retrieval measured 100 "
    "operations. The CSV values below are in microseconds (us), "
    "and represent batch timings, not per-operation timings."
)
para(
    "The CSV contains one recorded timing row per structure and dataset "
    "size. Do not interpret these values as separate best, average, "
    "and worst measurements unless the benchmark program explicitly "
    "exports those statistics."
)

with open(CSV_FILE, newline="", encoding="utf-8-sig") as f:
    rows = list(csv.DictReader(f))

columns = [
    "Structure", "DatasetSize", "Insertion_us",
    "Search1000_us", "Update1000_us",
    "Delete1000_us", "Priority100_us"
]
table_data = [[
    "Structure", "N", "Insert", "Search\n1000", "Update\n1000",
    "Delete\n1000", "Priority\n100"
]]
for r in rows:
    table_data.append([
        r["Structure"], r["DatasetSize"],
        r["Insertion_us"], r["Search1000_us"],
        r["Update1000_us"], r["Delete1000_us"],
        r["Priority100_us"]
    ])

t = Table(
    table_data,
    colWidths=[29*mm, 14*mm, 25*mm, 27*mm, 27*mm, 27*mm, 25*mm],
    repeatRows=1
)
t.setStyle(TableStyle([
    ("BACKGROUND", (0,0), (-1,0), colors.HexColor("#263b53")),
    ("TEXTCOLOR", (0,0), (-1,0), colors.white),
    ("GRID", (0,0), (-1,-1), 0.3, colors.grey),
    ("FONTNAME", (0,0), (-1,0), "Helvetica-Bold"),
    ("FONTSIZE", (0,0), (-1,-1), 6.2),
    ("PADDING", (0,0), (-1,-1), 3),
    ("VALIGN", (0,0), (-1,-1), "MIDDLE")
]))
story.append(t)
story.append(Spacer(1, 3*mm))
para(
    "The benchmark CSV also records operation success counts, AVL "
    "rotations, and Max Heap comparisons and swaps. Zero Dynamic Array "
    "counter values indicate that those counters were not instrumented; "
    "they do not mean that no comparisons or movements occurred."
)
para(
    "<b>Memory limitation:</b> Peak RAM usage was not measured by this "
    "benchmark. No memory figures or memory-performance conclusions "
    "are claimed."
)

# PAGE 4: All benchmark graphs in a two-column layout
plots = [
    ("insertion_time.png", "Insertion Time"),
    ("search_time_1000_operations.png", "Search Time - 1,000 Operations"),
    ("update_time_1000_operations.png", "Update Time - 1,000 Operations"),
    ("deletion_time_1000_operations.png", "Deletion Time - 1,000 Operations"),
    ("priority_retrieval_time_100_operations.png", "Priority Retrieval - 100 Operations")
]

story.append(PageBreak())
heading("4. Benchmark Graphs")

graph_cells = []

for filename, caption in plots:
    path = os.path.join(PLOTS, filename)
    img = Image(path)
    img._restrictSize(78*mm, 48*mm)

    graph_cells.append([
        Paragraph(caption, styles["SmallHeading"]),
        img
    ])

graph_data = [
    [graph_cells[0], graph_cells[1]],
    [graph_cells[2], graph_cells[3]],
    [graph_cells[4], ""]
]

graph_table = Table(
    graph_data,
    colWidths=[85*mm, 85*mm]
)

graph_table.setStyle(TableStyle([
    ("VALIGN", (0,0), (-1,-1), "TOP"),
    ("ALIGN", (0,0), (-1,-1), "CENTER"),
    ("LEFTPADDING", (0,0), (-1,-1), 2),
    ("RIGHTPADDING", (0,0), (-1,-1), 2),
    ("TOPPADDING", (0,0), (-1,-1), 5),
    ("BOTTOMPADDING", (0,0), (-1,-1), 5)
]))

story.append(graph_table)
# PAGE 5: Verdict and declaration
story.append(PageBreak())
heading("5. Comparative Verdict and Trade-off Analysis")
sub("Dynamic Array")
para(
    "Offers efficient insertion when event IDs are already known to "
    "be unique. Searching and deletion become expensive as the dataset "
    "grows. Deletion requires shifting subsequent elements."
)
sub("AVL Tree")
para(
    "Provides efficient ID-based searching, updating, and deletion "
    "because the tree remains balanced. Highest-priority retrieval "
    "requires scanning the tree."
)
sub("Binary Max Heap")
para(
    "Provides O(1) access to the highest-severity event at the root. "
    "However, arbitrary event ID operations require linear searching "
    "before updates or deletion."
)
sub("Overall comparison")
para(
    "In the recorded measurements, AVL Tree search was faster than "
    "the other structures, and Max Heap priority retrieval was fastest. "
    "Dynamic Array deletion was substantially slower at larger dataset "
    "sizes. These results demonstrate that no single structure is "
    "optimal for every operation."
)

heading("6. Conclusion and AI/Reference Declaration")
para(
    "NetSentinel compares three data structures for network-event "
    "analytics using synthetic datasets, correctness tests, a mixed "
    "operation workload, timing measurements, and performance graphs. "
    "The dataset validator reported 100,000 valid unique records, "
    "the correctness suite passed all 45 tests, and the mixed workload "
    "completed 10,000 operations per structure."
)
para(
    "<b>References:</b> Data Structures course materials, C++ language "
    "documentation, and standard algorithmic complexity concepts."
)
para(
    "<b>AI Declaration:</b> AI assistance was used for learning support, "
    "debugging guidance, and documentation preparation. The project "
    "implementation, testing, benchmark execution, and evaluation were "
    "carried out as part of this academic project."
)

def footer(canvas, document):
    canvas.saveState()
    canvas.setFont("Helvetica", 7)
    canvas.setFillColor(colors.grey)
    canvas.drawString(16*mm, 8*mm, "NetSentinel | Data Structures Semester Project")
    canvas.drawRightString(A4[0]-16*mm, 8*mm, f"Page {document.page}")
    canvas.restoreState()

doc.build(story, onFirstPage=footer, onLaterPages=footer)

print("PDF generated:", PDF)
print("PDF size:", os.path.getsize(PDF), "bytes")
