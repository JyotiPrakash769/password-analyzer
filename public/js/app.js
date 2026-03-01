let securityChart = null;

const stateColors = {
    'Very Weak': '#f85149',
    'Weak': '#d29922',
    'Fair': '#2ea043',
    'Strong': '#238636',
    'Very Strong': '#00ffaa'
};

const stateWidths = {
    'Very Weak': '20%',
    'Weak': '40%',
    'Fair': '60%',
    'Strong': '80%',
    'Very Strong': '100%'
};

document.addEventListener('DOMContentLoaded', () => {
    const input = document.getElementById('password-input');
    const toggleBtn = document.getElementById('toggle-visibility');
    const generateBtn = document.getElementById('generate-btn');
    const resultsSection = document.getElementById('results-section');

    initChart();

    input.addEventListener('input', (e) => {
        const val = e.target.value;
        if (val.length === 0) {
            resultsSection.style.display = 'none';
        } else {
            resultsSection.style.display = 'grid';
            analyzePassword(val);
        }
    });

    toggleBtn.addEventListener('click', () => {
        if (input.type === 'password') {
            input.type = 'text';
            toggleBtn.innerHTML = '<i class="fa-solid fa-eye-slash"></i>';
        } else {
            input.type = 'password';
            toggleBtn.innerHTML = '<i class="fa-solid fa-eye"></i>';
        }
    });

    generateBtn.addEventListener('click', async () => {
        try {
            const res = await fetch('/api/generate', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ length: 16 })
            });
            const data = await res.json();
            input.value = data.password;

            input.dispatchEvent(new Event('input'));

            if (input.type === 'password') {
                toggleBtn.click(); // Switch to text mode so they see the generated pw
            }
        } catch (err) {
            console.error('Generation failed', err);
        }
    });
});

async function analyzePassword(password) {
    try {
        const res = await fetch('/api/analyze', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ password })
        });
        const data = await res.json();
        updateUI(password, data);
    } catch (err) {
        console.error('Analysis failed', err);
    }
}

function updateUI(password, data) {
    const strText = document.getElementById('strength-text');
    const strBar = document.getElementById('strength-bar');
    const strength = data.entropy.strength;

    strText.textContent = strength;
    strText.style.color = stateColors[strength];
    strBar.style.width = stateWidths[strength];
    strBar.style.backgroundColor = stateColors[strength];

    document.getElementById('crack-time-display').textContent = data.crack_time.display;

    if (data.crack_time.algorithms) {
        document.getElementById('time-md5').textContent = data.crack_time.algorithms.md5;
        document.getElementById('time-bcrypt').textContent = data.crack_time.algorithms.bcrypt;
        document.getElementById('time-argon2').textContent = data.crack_time.algorithms.argon2;
    }

    document.getElementById('entropy-display').textContent = data.entropy.bits.toFixed(1) + ' Bits';
    document.getElementById('charset-display').textContent = 'Charset Size: ' + data.entropy.charset_size;

    const dictBadge = document.getElementById('dictionary-result');
    const subText = document.getElementById('substring-match-text');

    if (data.dictionary.is_common_exact) {
        dictBadge.textContent = 'Exact Dictionary Match';
        dictBadge.className = 'status-badge danger';
        subText.textContent = 'This password is in our 10k most common list.';
    } else if (data.dictionary.has_common_substring) {
        dictBadge.textContent = 'Common Substring Found';
        dictBadge.className = 'status-badge danger';
        subText.textContent = 'Contains a commonly used word pattern.';
    } else {
        dictBadge.textContent = 'Safe';
        dictBadge.className = 'status-badge safe';
        subText.textContent = 'No dictionary matches found.';
    }

    const hibpBadge = document.getElementById('hibp-result');
    const hibpText = document.getElementById('hibp-match-text');
    if (data.hibp && data.hibp.is_pwned) {
        hibpBadge.textContent = 'DATA BREACH FOUND';
        hibpBadge.className = 'status-badge danger';
        hibpText.textContent = `Pwned ${data.hibp.count.toLocaleString()} times in known breaches. NEVER USE THIS.`;
    } else {
        hibpBadge.textContent = 'Clean / Not Pwned';
        hibpBadge.className = 'status-badge safe';
        hibpText.textContent = 'Checked securely via k-Anonymity pattern.';
    }

    const patternsList = document.getElementById('patterns-list');
    patternsList.innerHTML = '';

    if (data.patterns && data.patterns.length > 0) {
        data.patterns.forEach(p => {
            const li = document.createElement('li');
            li.innerHTML = `<strong>${p.type}:</strong> ${p.value} <span style="float:right;color:#f85149">Risk: +${p.risk_score}</span>`;
            patternsList.appendChild(li);
        });
    } else {
        const li = document.createElement('li');
        li.style.background = 'rgba(46, 160, 67, 0.1)';
        li.style.borderLeftColor = 'var(--strong)';
        li.innerHTML = 'No predictable patterns detected.';
        patternsList.appendChild(li);
    }

    let lengthScore = Math.min(password.length * 5, 100);
    let entropyScore = Math.min((data.entropy.bits / 128) * 100, 100);
    let unpredictability = Math.max(100 - data.total_risk_score, 0);
    let uniqueness = data.dictionary.is_common_exact ? 0 : (data.dictionary.has_common_substring ? 50 : 100);

    updateChart([lengthScore, entropyScore, unpredictability, uniqueness]);
}

function initChart() {
    const ctx = document.getElementById('securityChart').getContext('2d');

    Chart.defaults.color = '#8b949e';
    Chart.defaults.font.family = 'Inter';

    securityChart = new Chart(ctx, {
        type: 'radar',
        data: {
            labels: ['Length', 'Entropy', 'Unpredictability', 'Uniqueness'],
            datasets: [{
                label: 'Security Profile',
                data: [0, 0, 0, 0],
                backgroundColor: 'rgba(88, 166, 255, 0.2)',
                borderColor: 'rgba(88, 166, 255, 1)',
                pointBackgroundColor: '#00ffaa',
                pointBorderColor: '#fff',
                pointHoverBackgroundColor: '#fff',
                pointHoverBorderColor: '#00ffaa',
                borderWidth: 2,
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            scales: {
                r: {
                    angleLines: { color: 'rgba(255, 255, 255, 0.1)' },
                    grid: { color: 'rgba(255, 255, 255, 0.1)' },
                    pointLabels: { font: { size: 12 }, color: '#e6edf3' },
                    ticks: {
                        display: false,
                        min: 0,
                        max: 100
                    }
                }
            },
            plugins: {
                legend: { display: false }
            }
        }
    });
}

function updateChart(dataPoints) {
    if (securityChart) {
        securityChart.data.datasets[0].data = dataPoints;

        const avg = dataPoints.reduce((a, b) => a + b, 0) / 4;
        let color = 'rgba(88, 166, 255, 1)';
        let bg = 'rgba(88, 166, 255, 0.2)';

        if (avg < 40) { color = '#f85149'; bg = 'rgba(248, 81, 73, 0.2)'; }
        else if (avg > 80) { color = '#00ffaa'; bg = 'rgba(0, 255, 170, 0.2)'; }

        securityChart.data.datasets[0].borderColor = color;
        securityChart.data.datasets[0].backgroundColor = bg;

        securityChart.update();
    }
}
