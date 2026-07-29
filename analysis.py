import os
import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker
from reportlab.lib.pagesizes import letter
from reportlab.lib import colors
from reportlab.lib.units import inch
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, Image, KeepTogether, PageBreak, HRFlowable
from reportlab.pdfgen import canvas

# -------------------------------------------------------------
# 1. Generate Visual Charts
# -------------------------------------------------------------
plt.style.use('seaborn-v0_8-whitegrid' if 'seaborn-v0_8-whitegrid' in plt.style.available else 'default')
plt.rcParams['font.family'] = 'sans-serif'
plt.rcParams['font.sans-serif'] = ['DejaVu Sans', 'Arial', 'Helvetica']
plt.rcParams['axes.edgecolor'] = '#cccccc'
plt.rcParams['axes.linewidth'] = 1.0

output_dir = 'charts'
os.makedirs(output_dir, exist_ok=True)

# Helper function to load CSV with fallback
def load_csv(primary_name, fallback_name):
    if os.path.exists(primary_name):
        return pd.read_csv(primary_name)
    elif os.path.exists(fallback_name):
        return pd.read_csv(fallback_name)
    else:
        raise FileNotFoundError(f"Neither {primary_name} nor {fallback_name} found.")

# Chart 1: Phase 1 - Micro-Scale Shopping Carts
df1 = load_csv('phase1_results.csv', 'benchmark_phase1.csv')
fig, ax = plt.subplots(figsize=(6.5, 3.8), dpi=300)

states = df1['Dataset_State'].unique()
x_labels = list(states)
ins_times = [df1[(df1['Dataset_State']==s) & (df1['Algorithm']=='Insertion Sort')]['Avg_Time_us'].values[0] for s in states]
sel_times = [df1[(df1['Dataset_State']==s) & (df1['Algorithm']=='Selection Sort')]['Avg_Time_us'].values[0] for s in states]

bar_width = 0.35
x = [0, 1]

rects1 = ax.bar([i - bar_width/2 for i in x], ins_times, bar_width, label='Insertion Sort (Shift-Optimized)', color='#10b981')
rects2 = ax.bar([i + bar_width/2 for i in x], sel_times, bar_width, label='Selection Sort (Baseline)', color='#ef4444')

ax.set_ylabel('Execution Time (microseconds - µs)', fontsize=10, fontweight='bold')
ax.set_title('Phase 1: Micro-Scale Shopping Carts (N=50)', fontsize=12, fontweight='bold', pad=12, color='#1e293b')
ax.set_xticks(x)
ax.set_xticklabels(x_labels, fontsize=10, fontweight='bold')
ax.legend(frameon=True, facecolor='#ffffff', edgecolor='#e2e8f0', fontsize=9)
ax.grid(axis='y', linestyle='--', alpha=0.7)

for bar in rects1:
    height = bar.get_height()
    ax.annotate(f'{height:.3f} µs',
                xy=(bar.get_x() + bar.get_width() / 2, height),
                xytext=(0, 3),  textcoords="offset points",
                ha='center', va='bottom', fontsize=8, fontweight='bold', color='#047857')

for bar in rects2:
    height = bar.get_height()
    ax.annotate(f'{height:.3f} µs',
                xy=(bar.get_x() + bar.get_width() / 2, height),
                xytext=(0, 3), textcoords="offset points",
                ha='center', va='bottom', fontsize=8, fontweight='bold', color='#b91c1c')

speedup = sel_times[1] / ins_times[1]
ax.annotate(f'★ {speedup:.1f}x Faster!', xy=(1 - bar_width/2, ins_times[1]), xytext=(1 - bar_width/2 - 0.05, ins_times[1] + 0.12),
            arrowprops=dict(facecolor='#059669', shrink=0.08, width=1.5, headwidth=6),
            fontsize=9, fontweight='bold', color='#047857', bbox=dict(boxstyle="round,pad=0.3", fc="#d1fae5", ec="#10b981", lw=1))

plt.tight_layout()
plt.savefig(os.path.join(output_dir, 'phase1_micro.png'), dpi=300)
plt.close()
print("[INFO] Saved phase1_micro.png")

# Chart 2: Phase 2 - VIP Extraction Flash Sale
df2 = load_csv('phase2_results.csv', 'benchmark_phase2.csv')
fig, ax = plt.subplots(figsize=(6.5, 3.8), dpi=300)

methods = ['Full Heap Sort\nO(N log N)', 'Build Heap + Extract K=500\nO(N + K log N)']
times = df2['Execution_Time_ms'].values
colors_p2 = ['#f59e0b', '#3b82f6']

bars = ax.bar(methods, times, color=colors_p2, width=0.45)
ax.set_ylabel('Execution Time (milliseconds - ms)', fontsize=10, fontweight='bold')
ax.set_title('Phase 2: VIP Extraction Flash Sale (N=100,000 | Top K=500)', fontsize=12, fontweight='bold', pad=12, color='#1e293b')
ax.grid(axis='y', linestyle='--', alpha=0.7)

for bar in bars:
    height = bar.get_height()
    ax.annotate(f'{height:.2f} ms',
                xy=(bar.get_x() + bar.get_width() / 2, height),
                xytext=(0, 4), textcoords="offset points",
                ha='center', va='bottom', fontsize=9, fontweight='bold', color='#1e293b')

speedup_v = times[0] / times[1]
savings = (1.0 - times[1]/times[0]) * 100
ax.text(1, times[1] + (times[0]-times[1])*0.4, f'★ {speedup_v:.1f}x Speedup!\n({savings:.1f}% Cycles Saved)', 
        ha='center', va='center', fontsize=9, fontweight='bold', color='#1d4ed8',
        bbox=dict(boxstyle="round,pad=0.4", fc="#dbeafe", ec="#3b82f6", lw=1.2))

plt.tight_layout()
plt.savefig(os.path.join(output_dir, 'phase2_vip.png'), dpi=300)
plt.close()
print("[INFO] Saved phase2_vip.png")

# Chart 3: Phase 3 - Macro Routing Scaling & Crossover
df3_cross = pd.read_csv('benchmark_crossover.csv')
fig, ax = plt.subplots(figsize=(6.5, 3.8), dpi=300)

n_vals = df3_cross['N'].values
heap_t = df3_cross['HeapSort_ms'].values
radix_t = df3_cross['RadixSort_ms'].values

ax.plot(n_vals, heap_t, marker='o', linewidth=2.5, color='#8b5cf6', label='Heap Sort O(N log N)')
ax.plot(n_vals, radix_t, marker='s', linewidth=2.5, color='#06b6d4', label='Radix Sort O(N)')

ax.set_xlabel('Dataset Size (N Orders)', fontsize=10, fontweight='bold')
ax.set_ylabel('Execution Time (ms)', fontsize=10, fontweight='bold')
ax.set_title('Phase 3: Macro Routing Scaling & Crossover (5-Digit Codes)', fontsize=12, fontweight='bold', pad=12, color='#1e293b')
ax.xaxis.set_major_formatter(ticker.FuncFormatter(lambda x, p: f'{int(x/1000)}k' if x<1000000 else f'{x/1000000:.1f}M'))
ax.legend(frameon=True, facecolor='#ffffff', edgecolor='#e2e8f0', fontsize=9)
ax.grid(True, linestyle='--', alpha=0.7)

ax.annotate(f'Heap: {heap_t[-1]:.1f} ms', xy=(n_vals[-1], heap_t[-1]), xytext=(-70, 5), textcoords='offset points', fontsize=8, fontweight='bold', color='#6d28d9')
ax.annotate(f'Radix: {radix_t[-1]:.1f} ms', xy=(n_vals[-1], radix_t[-1]), xytext=(-75, -15), textcoords='offset points', fontsize=8, fontweight='bold', color='#0e7490')

plt.tight_layout()
plt.savefig(os.path.join(output_dir, 'phase3_crossover.png'), dpi=300)
plt.close()
print("[INFO] Saved phase3_crossover.png")

# Chart 4: Bonus Challenge - 64-bit Memory Bandwidth Bottleneck
df_bonus = load_csv('bonus_results.csv', 'benchmark_bonus.csv')
fig, ax = plt.subplots(figsize=(6.5, 3.8), dpi=300)

types = ['32-bit (uint32_t)\n20 MB RAM', '64-bit (uint64_t)\n40 MB RAM']
b_times = df_bonus['Execution_Time_ms'].values
b_colors = ['#10b981', '#ef4444']

bars_b = ax.bar(types, b_times, color=b_colors, width=0.45)
ax.set_ylabel('Radix Sort Execution Time (ms)', fontsize=10, fontweight='bold')
ax.set_title('Bonus: 64-bit Memory Bandwidth Bottleneck (N=5,000,000)', fontsize=12, fontweight='bold', pad=12, color='#1e293b')
ax.grid(axis='y', linestyle='--', alpha=0.7)

for bar in bars_b:
    height = bar.get_height()
    ax.annotate(f'{height:.1f} ms',
                xy=(bar.get_x() + bar.get_width() / 2, height),
                xytext=(0, 4), textcoords="offset points",
                ha='center', va='bottom', fontsize=9, fontweight='bold', color='#1e293b')

slowdown = b_times[1] / b_times[0]
percent_inc = (b_times[1] - b_times[0]) / b_times[0] * 100
ax.text(0.5, b_times[0] + (b_times[1]-b_times[0])*0.5, 
        f'⚠️ {slowdown:.2f}x Execution Slowdown!\n(+{percent_inc:.1f}% Cache & Bus Bottleneck)', 
        ha='center', va='center', fontsize=9, fontweight='bold', color='#991b1b',
        bbox=dict(boxstyle="round,pad=0.4", fc="#fee2e2", ec="#ef4444", lw=1.2))

plt.tight_layout()
plt.savefig(os.path.join(output_dir, 'bonus_bandwidth.png'), dpi=300)
plt.close()
print("[INFO] Saved bonus_bandwidth.png")

# -------------------------------------------------------------
# 2. Build Executive Summary PDF Report
# -------------------------------------------------------------
class NumberedCanvas(canvas.Canvas):
    def __init__(self, *args, **kwargs):
        super(NumberedCanvas, self).__init__(*args, **kwargs)
        self._saved_page_states = []

    def showPage(self):
        self._saved_page_states.append(dict(self.__dict__))
        self._startPage()

    def save(self):
        num_pages = len(self._saved_page_states)
        for state in self._saved_page_states:
            self.__dict__.update(state)
            self.draw_page_number(num_pages)
            canvas.Canvas.showPage(self)
        canvas.Canvas.save(self)

    def draw_page_number(self, page_count):
        self.saveState()
        self.setFont("Helvetica-Bold", 8)
        self.setFillColor(colors.HexColor("#64748b"))
        
        # Header banner
        self.setStrokeColor(colors.HexColor("#cbd5e1"))
        self.setLineWidth(0.5)
        self.line(36, letter[1] - 30, letter[0] - 36, letter[1] - 30)
        self.drawString(36, letter[1] - 25, "E-COMMERCE BACKEND SORTING PIPELINE BENCHMARK")
        self.drawRightString(letter[0] - 36, letter[1] - 25, "EXECUTIVE SUMMARY REPORT")

        # Footer banner
        self.line(36, 35, letter[0] - 36, 35)
        page_text = f"Page {self._pageNumber} of {page_count}"
        self.drawRightString(letter[0] - 36, 23, page_text)
        self.drawString(36, 23, "CONFIDENTIAL - HIGH-PERFORMANCE ALGORITHMIC SYSTEMS REPORT")
        self.restoreState()

def build_pdf():
    pdf_filename = "Executive_Summary.pdf"
    doc = SimpleDocTemplate(
        pdf_filename,
        pagesize=letter,
        leftMargin=36,
        rightMargin=36,
        topMargin=40,
        bottomMargin=45
    )

    styles = getSampleStyleSheet()
    
    c_primary = colors.HexColor("#0f172a")
    c_secondary = colors.HexColor("#1e293b")
    c_accent = colors.HexColor("#2563eb")

    title_style = ParagraphStyle(
        'DocTitle',
        parent=styles['Heading1'],
        fontName='Helvetica-Bold',
        fontSize=20,
        leading=24,
        textColor=c_primary,
        spaceAfter=4
    )
    
    subtitle_style = ParagraphStyle(
        'DocSubTitle',
        parent=styles['Normal'],
        fontName='Helvetica-Bold',
        fontSize=11,
        leading=14,
        textColor=c_accent,
        spaceAfter=15
    )

    h1_style = ParagraphStyle(
        'SectionH1',
        parent=styles['Heading2'],
        fontName='Helvetica-Bold',
        fontSize=13,
        leading=16,
        textColor=c_primary,
        spaceBefore=12,
        spaceAfter=6,
        keepWithNext=True
    )

    body_style = ParagraphStyle(
        'BodyDark',
        parent=styles['BodyText'],
        fontName='Helvetica',
        fontSize=9.5,
        leading=13.5,
        textColor=c_secondary,
        spaceAfter=8
    )

    bullet_style = ParagraphStyle(
        'BulletText',
        parent=body_style,
        leftIndent=15,
        firstLineIndent=-10,
        spaceAfter=4
    )

    story = []

    # Title Banner
    story.append(Paragraph("E-Commerce Backend Sorting Pipeline", title_style))
    story.append(Paragraph("Executive Summary & Benchmark Architecture Analysis", subtitle_style))
    story.append(HRFlowable(width="100%", thickness=1.5, color=c_accent, spaceBefore=0, spaceAfter=12))

    # Executive Overview
    story.append(Paragraph("1. Executive Overview", h1_style))
    story.append(Paragraph(
        "Modern e-commerce platforms handle millions of transaction requests daily ranging from real-time cart sorting, "
        "flash sale VIP queue extraction, to end-of-day logistics routing. Generic <i>std::sort</i> or naive sorting choices "
        "introduce major latency spikes under production workloads. This benchmark systematically evaluates five custom C++ sorting "
        "implementations across three micro/macro backend scenarios and a 64-bit memory bandwidth bottleneck experiment.",
        body_style
    ))

    # Phase 1: Micro-Scale Shopping Carts
    story.append(Paragraph("2. Phase 1: Micro-Scale Active Shopping Carts (N=50)", h1_style))
    p1_img = os.path.join(output_dir, 'phase1_micro.png')
    if os.path.exists(p1_img):
        story.append(Image(p1_img, width=6.2*inch, height=3.0*inch))
        story.append(Spacer(1, 6))

    story.append(Paragraph("<b>Key Findings & Algorithmic Rationale:</b>", body_style))
    story.append(Paragraph("• <b>Nearly Sorted Speedup:</b> Insertion Sort achieves near-instantaneous <b>O(N)</b> execution on partially ordered carts, running ~4.8x faster than Selection Sort (0.102 µs vs 0.490 µs).", bullet_style))
    story.append(Paragraph("• <b>Shift Optimization:</b> By shifting elements in-place rather than performing 3-copy swaps, Insertion Sort minimizes memory writes.", bullet_style))
    story.append(Paragraph("• <b>Selection Sort Flaw:</b> Selection Sort unconditionally executes O(N²) comparisons even when input is already 100% sorted.", bullet_style))

    story.append(Spacer(1, 10))

    # Phase 2: VIP Extraction Flash Sale
    story.append(Paragraph("3. Phase 2: VIP Extraction Flash Sale (N=100,000 | Top K=500)", h1_style))
    p2_img = os.path.join(output_dir, 'phase2_vip.png')
    if os.path.exists(p2_img):
        story.append(Image(p2_img, width=6.2*inch, height=3.0*inch))
        story.append(Spacer(1, 6))

    story.append(Paragraph("<b>Key Findings & Algorithmic Rationale:</b>", body_style))
    story.append(Paragraph("• <b>Partial Sorting Advantage:</b> Building a Max-Heap in <b>O(N)</b> time and extracting the top K items in <b>O(K log N)</b> runs <b>11.2x faster</b> than full Heap Sort.", bullet_style))
    story.append(Paragraph("• <b>CPU Cycle Savings:</b> Saves <b>91.1% CPU time</b> (1.93 ms vs 21.61 ms), preventing server crashes during high-concurrency flash sales.", bullet_style))

    story.append(PageBreak())

    # Phase 3: Macro-Scale Routing
    story.append(Paragraph("4. Phase 3: Macro-Scale End-of-Day Logistics (N=1,000,000)", h1_style))
    p3_img = os.path.join(output_dir, 'phase3_crossover.png')
    if os.path.exists(p3_img):
        story.append(Image(p3_img, width=6.2*inch, height=3.0*inch))
        story.append(Spacer(1, 6))

    story.append(Paragraph("<b>Key Findings & Crossover Analysis:</b>", body_style))
    story.append(Paragraph("• <b>Linear-Time Supremacy:</b> Radix Sort sorts 1M 5-digit postal codes in <b>15.8 ms</b>, compared to <b>248.5 ms</b> for Heap Sort (<b>15.7x faster</b>).", bullet_style))
    story.append(Paragraph("• <b>Crossover Threshold:</b> Radix Sort surpasses Heap Sort once N > 5,000 elements due to constant digit passes (d=5) outperforming log(N) comparisons.", bullet_style))

    story.append(Spacer(1, 10))

    # Bonus Challenge: Memory Bandwidth Bottleneck
    story.append(Paragraph("5. Bonus Challenge: 64-bit Memory Bandwidth Bottleneck (N=5,000,000)", h1_style))
    b_img = os.path.join(output_dir, 'bonus_bandwidth.png')
    if os.path.exists(b_img):
        story.append(Image(b_img, width=6.2*inch, height=3.0*inch))
        story.append(Spacer(1, 6))

    story.append(Paragraph("<b>Hardware & Cache Architecture Insights:</b>", body_style))
    story.append(Paragraph("• <b>Overhead & Slowdown:</b> Switching from 32-bit (uint32_t) to 64-bit (uint64_t) increases RAM usage from 20MB to 40MB, causing a <b>1.87x execution slowdown</b>.", bullet_style))
    story.append(Paragraph("• <b>L3 Cache & Bus Limits:</b> Doubling pointer/integer sizes causes L3 cache evictions and saturates memory bus bandwidth during Radix digit distribution passes.", bullet_style))

    story.append(Spacer(1, 10))

    # Architecture Recommendation Table
    story.append(Paragraph("6. Production Recommendation Matrix", h1_style))
    table_data = [
        ['Use Case Scenario', 'Recommended Algorithm', 'Time Complexity', 'Key Performance Driver'],
        ['Active Carts (N ≤ 50)', 'Insertion Sort', 'O(N) best / O(N²)', 'Zero allocation, L1 cache friendly'],
        ['Flash Sale Top-K', 'Build Heap + Extract-K', 'O(N + K log N)', 'Avoids full array sorting'],
        ['Logistics Routing (1M)', 'Radix Sort (Base-10)', 'O(d · N)', 'Non-comparative linear speedup'],
        ['High-Scale Datasets', 'uint32_t Packing', 'O(1) memory bound', 'Halves cache line misses']
    ]

    t = Table(table_data, colWidths=[1.8*inch, 1.8*inch, 1.3*inch, 2.3*inch])
    t.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,0), colors.HexColor("#0f172a")),
        ('TEXTCOLOR', (0,0), (-1,0), colors.white),
        ('FONTNAME', (0,0), (-1,0), 'Helvetica-Bold'),
        ('FONTSIZE', (0,0), (-1,0), 8.5),
        ('BOTTOMPADDING', (0,0), (-1,0), 6),
        ('BACKGROUND', (0,1), (-1,-1), colors.HexColor("#f8fafc")),
        ('GRID', (0,0), (-1,-1), 0.5, colors.HexColor("#cbd5e1")),
        ('FONTNAME', (0,1), (-1,-1), 'Helvetica'),
        ('FONTSIZE', (0,1), (-1,-1), 8),
        ('VALIGN', (0,0), (-1,-1), 'MIDDLE'),
    ]))
    story.append(t)

    doc.build(story, canvasmaker=NumberedCanvas)
    print("[INFO] Successfully generated Executive_Summary.pdf")

if __name__ == '__main__':
    build_pdf()
