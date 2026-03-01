// ========== CONFIGURATION ==========
const SUPABASE_URL = 'https://udboiqbmaioeettqkksu.supabase.co';
const SUPABASE_KEY = 'eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJpc3MiOiJzdXBhYmFzZSIsInJlZiI6InVkYm9pcWJtYWlvZWV0dHFra3N1Iiwicm9sZSI6ImFub24iLCJpYXQiOjE3NjgyMzI0MjUsImV4cCI6MjA4MzgwODQyNX0.WqgbvIcd-PsZU_T7xBdMbGVpDe8kYrFPzYwnBsS1Uls';

// ========== UTILITY FUNCTIONS ==========
async function fetchData(table, select = '*', filter = '') {
    const url = `${SUPABASE_URL}/rest/v1/${table}?select=${select}${filter}`;
    const response = await fetch(url, {
        headers: {
            'apikey': SUPABASE_KEY,
            'Authorization': `Bearer ${SUPABASE_KEY}`
        }
    });
    return await response.json();
}

async function insertData(table, data) {
    const url = `${SUPABASE_URL}/rest/v1/${table}`;
    const response = await fetch(url, {
        method: 'POST',
        headers: {
            'apikey': SUPABASE_KEY,
            'Authorization': `Bearer ${SUPABASE_KEY}`,
            'Content-Type': 'application/json',
            'Prefer': 'return=minimal'
        },
        body: JSON.stringify(data)
    });
    return response.ok;
}

async function updateData(table, filter, data) {
    const url = `${SUPABASE_URL}/rest/v1/${table}?${filter}`;
    const response = await fetch(url, {
        method: 'PATCH',
        headers: {
            'apikey': SUPABASE_KEY,
            'Authorization': `Bearer ${SUPABASE_KEY}`,
            'Content-Type': 'application/json',
            'Prefer': 'return=minimal'
        },
        body: JSON.stringify(data)
    });
    return response.ok;
}

function showAlert(elementId, message, type) {
    const alert = document.getElementById(elementId);
    alert.className = `alert ${type}`;
    alert.textContent = message;
    alert.style.display = 'block';
    setTimeout(() => alert.style.display = 'none', 5000);
}

function showPage(pageId) {
    document.querySelectorAll('.page').forEach(page => page.classList.remove('active'));
    document.getElementById(pageId).classList.add('active');

    if (pageId === 'home') loadDashboard();
    if (pageId === 'users') loadUsers();
    if (pageId === 'recharge') loadRechargeUsers();
    if (pageId === 'transactions') loadTransactions();
}

// ========== DASHBOARD ==========
async function loadDashboard() {
    const users = await fetchData('users');
    const transactions = await fetchData('transactions');

    const totalBalance = users.reduce((sum, u) => sum + parseFloat(u.wallet_balance), 0);

    document.getElementById('totalUsers').textContent = users.length;
    document.getElementById('totalBalance').textContent = '₹' + totalBalance.toFixed(2);
    document.getElementById('totalTransactions').textContent = transactions.length;
}

// ========== USERS PAGE ==========
async function loadUsers() {
    document.getElementById('usersLoading').style.display = 'block';
    document.getElementById('usersTable').style.display = 'none';

    const users = await fetchData('users');
    const tbody = document.getElementById('usersBody');
    tbody.innerHTML = '';

    users.forEach(user => {
        const row = `<tr>
                    <td>${user.rfid_uid}</td>
                    <td>${user.name}</td>
                    <td>${user.phone}</td>
                    <td>₹${parseFloat(user.wallet_balance).toFixed(2)}</td>
                    <td><button class="action-btn" onclick="quickRecharge('${user.rfid_uid}')">Recharge</button></td>
                </tr>`;
        tbody.innerHTML += row;
    });

    document.getElementById('usersLoading').style.display = 'none';
    document.getElementById('usersTable').style.display = 'table';
}

function quickRecharge(uid) {
    showPage('recharge');
    document.getElementById('rechargeUid').value = uid;
}

// ========== ADD USER ==========
document.getElementById('addUserForm').addEventListener('submit', async (e) => {
    e.preventDefault();

    const data = {
        rfid_uid: document.getElementById('newRfidUid').value.toUpperCase(),
        name: document.getElementById('newName').value,
        phone: document.getElementById('newPhone').value,
        wallet_balance: parseFloat(document.getElementById('newBalance').value)
    };

    const success = await insertData('users', data);

    if (success) {
        showAlert('addUserAlert', 'User added successfully!', 'success');
        document.getElementById('addUserForm').reset();
    } else {
        showAlert('addUserAlert', 'Error adding user. UID might already exist.', 'error');
    }
});

// ========== RECHARGE ==========
async function loadRechargeUsers() {
    const users = await fetchData('users', 'rfid_uid,name');
    const select = document.getElementById('rechargeUid');
    select.innerHTML = '<option value="">Select User</option>';

    users.forEach(user => {
        select.innerHTML += `<option value="${user.rfid_uid}">${user.name} (${user.rfid_uid})</option>`;
    });
}

document.getElementById('rechargeForm').addEventListener('submit', async (e) => {
    e.preventDefault();

    const uid = document.getElementById('rechargeUid').value;
    const amount = parseFloat(document.getElementById('rechargeAmount').value);

    const users = await fetchData('users', 'wallet_balance', `&rfid_uid=eq.${uid}`);
    const currentBalance = parseFloat(users[0].wallet_balance);
    const newBalance = currentBalance + amount;

    const success = await updateData('users', `rfid_uid=eq.${uid}`, {
        wallet_balance: newBalance
    });

    if (success) {
        showAlert('rechargeAlert', `Recharged successfully! New balance: ₹${newBalance.toFixed(2)}`, 'success');
        document.getElementById('rechargeForm').reset();
    } else {
        showAlert('rechargeAlert', 'Error recharging wallet.', 'error');
    }
});

// ========== TRANSACTIONS ==========
async function loadTransactions() {
    document.getElementById('transactionsLoading').style.display = 'block';
    document.getElementById('transactionsTable').style.display = 'none';

    const transactions = await fetchData('transactions', '*', '&order=timestamp.desc');
    const tbody = document.getElementById('transactionsBody');
    tbody.innerHTML = '';

    transactions.forEach(t => {
        const date = new Date(t.timestamp).toLocaleString();
        const row = `<tr>
                    <td>${date}</td>
                    <td>${t.rfid_uid}</td>
                    <td>${parseFloat(t.fuel_amount).toFixed(2)} L</td>
                    <td>₹${parseFloat(t.cost).toFixed(2)}</td>
                </tr>`;
        tbody.innerHTML += row;
    });

    document.getElementById('transactionsLoading').style.display = 'none';
    document.getElementById('transactionsTable').style.display = 'table';
}

// ========== INITIALIZE ==========
window.onload = () => {
    loadDashboard();
};
