import os
import re
import numpy as np
import matplotlib.pyplot as plt


def plot_states_and_heatmap(
        log_dir='logs',
        num_pages=17,
        desired_bins=300,
        max_time_s=60
):
    pattern_state = re.compile(
        r'\[(\d+)\]\s+PID=(\d+)\s+(waiting|read|write|release)',
        re.IGNORECASE
    )
    pattern_rw = re.compile(r'\[(\d+)\].*page\s+(\d+)', re.IGNORECASE)

    events_state = []
    events_rw = []

    for fn in os.listdir(log_dir):
        if not fn.endswith('.log'):
            continue
        with open(os.path.join(log_dir, fn), 'r', encoding='utf-8', errors='ignore') as f:
            for line in f:
                m = pattern_state.search(line)
                if m:
                    t, pid, st = m.groups()
                    events_state.append((int(t), int(pid), st.lower()))
                m2 = pattern_rw.search(line)
                if m2:
                    t2, pg = m2.groups()
                    events_rw.append((int(t2), int(pg)))

    if not events_state:
        print("Events not found!")
        return

    T0 = min(t for t, _, _ in events_state)

    pids = sorted({pid for _, pid, _ in events_state})
    pid_to_idx = {pid: i for i, pid in enumerate(pids)}

    state_info = {
        'waiting': ('Ожидание', 'gray', 'o'),
        'read': ('Чтение', 'blue', 's'),
        'write': ('Запись', 'red', '^'),
        'release': ('Освобожд.', 'green', 'd'),
    }

    fig, ax = plt.subplots(figsize=(12, 5))
    for st, (label, color, marker) in state_info.items():
        xs = [(t - T0) / 1000.0 for t, pid, s in events_state if s == st]
        ys = [pid_to_idx[pid] for t, pid, s in events_state if s == st]
        ax.scatter(xs, ys, c=color, marker=marker, s=20, alpha=0.7, label=label)

    ax.set_xlim(0, max_time_s)
    ax.set_yticks(range(len(pids)))
    ax.set_yticklabels(pids)
    ax.set_xlabel('Время, с')
    ax.set_ylabel('PID процесса')
    ax.set_title('Переходы состояний всех процессов')
    ax.legend(
        loc='upper center',
        bbox_to_anchor=(0.5, -0.15),
        ncol=4,
        title='Состояние'
    )
    plt.tight_layout()
    plt.subplots_adjust(bottom=0.25)
    plt.show()

    if not events_rw:
        print("Events not found!")
        return

    times_rw = [t for t, _ in events_rw]
    duration = max(times_rw) - T0
    bins = desired_bins
    delta_ms = duration / bins

    occ = np.zeros((num_pages, bins), dtype=int)
    for t, pg in events_rw:
        idx = int((t - T0) / delta_ms)
        if idx >= bins:
            idx = bins - 1
        occ[pg, idx] += 1

    fig, ax = plt.subplots(figsize=(12, 6))
    extent = [0, duration / 1000.0, 0, num_pages]
    im = ax.imshow(occ, aspect='auto', extent=extent, origin='lower')
    ax.set_xlim(0, max_time_s)
    ax.set_yticks(range(num_pages))
    ax.set_ylabel('Номер страницы')
    ax.set_xlabel('Время, с')
    ax.set_title(f'Тепловая карта: занятость страниц (ширина бина = {delta_ms:.1f} мс)')
    cbar = fig.colorbar(im, ax=ax)
    cbar.set_label('Число обращений')
    plt.tight_layout()
    plt.subplots_adjust(bottom=0.15)
    plt.show()


if __name__ == '__main__':
    log_dir = 'logs'
    if not os.path.isdir(log_dir):
        print(f"'{log_dir}' not found.")
    else:
        plot_states_and_heatmap(log_dir)
