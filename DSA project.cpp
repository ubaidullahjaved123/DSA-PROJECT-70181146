<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>Blood Bank Management System</title>
    <style>
        body { font-family: Arial; background: #f5f5f5; margin: 20px; }
        h1, h2 { color: darkred; }
        section { background: white; padding: 15px; margin: 15px 0; }
        button { background: darkred; color: white; padding: 8px; margin: 3px; border: none; cursor: pointer; }
        pre { white-space: pre-wrap; }
    </style>
</head>
<body>
    <h1>Blood Bank Management System</h1>
    <section>
        <h2>1. Donors - Linked List</h2>
        <button onclick="addDonor()">Add Donor</button>
        <button onclick="removeDonor()">Remove Donor</button>
        <button onclick="showDonors(prompt('Enter blood group'))">Search</button>
        <button onclick="showDonors('All')">Show All</button>
        <pre id="donors"></pre>
    </section>
    <section>
        <h2>2. Requests - Queue</h2>
        <button onclick="addRequest()">Add Request</button>
        <button onclick="processRequest()">Process First Request</button>
        <pre id="requests"></pre>
    </section>
    <section>
        <h2>3. Blood Stock - Array</h2>
        <button onclick="updateStock()">Update Stock</button>
        <pre id="stock"></pre>
    </section>
    <section>
        <h2>4. Compatibility - Directed Graph</h2>
        <button onclick="checkGraph(true)">Can Donate To</button>
        <button onclick="checkGraph(false)">Can Receive From</button>
        <pre id="result"></pre>
    </section>

    <script>
        // Blood groups used throughout the project.
        let groups = ['A+', 'A-', 'B+', 'B-', 'O+', 'O-', 'AB+', 'AB-'];

        // 1. SINGLY LINKED LIST
        let head = null;
        let nextId = 1;

        function insertDonor(name, group) {
            let node = { id: nextId++, name: name, group: group, next: null };
            node.next = head;
            head = node;
        }

        function addDonor() {
            let name = prompt('Enter donor name');
            let group = prompt('Enter blood group');
            if (!name || !groups.includes(group)) return;
            insertDonor(name, group);
            showDonors('All');
        }

        function removeDonor() {
            let id = Number(prompt('Enter donor ID'));
            let temp = head;
            let prev = null;
            while (temp !== null && temp.id !== id) {
                prev = temp;
                temp = temp.next;
            }
            if (temp === null) return alert('Donor not found');
            if (prev === null) head = temp.next;
            else prev.next = temp.next;
            showDonors('All');
        }

        function showDonors(group) {
            if (group === null) return;
            let temp = head;
            let text = '';
            let count = 0;
            while (temp !== null) {
                if (group === 'All' || temp.group === group) {
                    text += temp.id + ' | ' + temp.name + ' | ' + temp.group + '\n';
                    count++;
                }
                temp = temp.next;
            }
            document.getElementById('donors').textContent = text + 'Total matches: ' + count;
        }

        // 2. FIFO QUEUE (implemented with an array)
        let queue = [];

        function addRequest() {
            let name = prompt('Enter patient name');
            let group = prompt('Enter required blood group');
            if (!name || !groups.includes(group)) return;
            queue.push(name + ' | ' + group);
            showRequests();
        }

        function processRequest() {
            if (queue.length === 0) return alert('Queue is empty');
            alert('Processed: ' + queue.shift());
            showRequests();
        }

        function showRequests() {
            document.getElementById('requests').textContent = queue.join('\n') || 'No pending requests';
        }

        // 3. ARRAY
        let units = [50, 20, 45, 15, 60, 25, 30, 10];

        function updateStock() {
            let i = groups.indexOf(prompt('Enter blood group'));
            if (i === -1) return alert('Invalid blood group');
            let input = prompt('Enter units to add (+) or remove (-)');
            if (input === null || input.trim() === '') return;
            let change = Number(input);
            if (!Number.isInteger(change)) return alert('Enter a whole number');
            units[i] = units[i] + change;
            if (units[i] < 0) units[i] = 0;
            showStock();
        }

        function showStock() {
            let text = '';
            for (let i = 0; i < 8; i++) {
                text += groups[i] + ': ' + units[i] + ' units\n';
            }
            document.getElementById('stock').textContent = text;
        }

        // 4. DIRECTED GRAPH (adjacency matrix)
        // Rows = donors, columns = receivers; 1 means a directed edge.
        // Order: A+, A-, B+, B-, O+, O-, AB+, AB-
        let graph = [
            [1, 0, 0, 0, 0, 0, 1, 0],
            [1, 1, 0, 0, 0, 0, 1, 1],
            [0, 0, 1, 0, 0, 0, 1, 0],
            [0, 0, 1, 1, 0, 0, 1, 1],
            [1, 0, 1, 0, 1, 0, 1, 0],
            [1, 1, 1, 1, 1, 1, 1, 1],
            [0, 0, 0, 0, 0, 0, 1, 0],
            [0, 0, 0, 0, 0, 0, 1, 1]
        ];

        function checkGraph(donate) {
            let group = prompt('Enter blood group');
            let i = groups.indexOf(group);
            if (i === -1) return alert('Invalid blood group');
            let text = group + (donate ? ' can donate to: ' : ' can receive from: ');
            for (let j = 0; j < 8; j++) {
                if (donate && graph[i][j] === 1) text += groups[j] + ' ';
                if (!donate && graph[j][i] === 1) text += groups[j] + ' ';
            }
            document.getElementById('result').textContent = text;
        }

        // Sample data and initial display
        insertDonor('Ali', 'A+');
        insertDonor('Sara', 'B+');
        showDonors('All');
        showRequests();
        showStock();
    </script>
</body>
</html>
