#include <iostream>
#include <string>
using namespace std;
struct sv {
	string hoten;
	char mssv[10];
	int ns;
	float gpa;
};

struct node {
	sv data;
	node* next;
};

node* newnode(const sv& x) {
	node* p = new node;
	p->data = x;
	p->next = NULL;
	return p;
}

int count(node* p) {
	int s = 0;
	while (p) { ++s; p = p->next; }
	return s;
}

void sv_display(node* p) {
	if (!p) { cout << "danh sach rong\n"; return; }
	int idx = 1;
	while (p) {
		cout << "sv " << idx++ << '\n';
		cout << "ho va ten: " << p->data.hoten << '\n';
		cout << "mssv: " << p->data.mssv << '\n';
		cout << "nam sinh: " << p->data.ns << '\n';
		cout << "gpa: " << p->data.gpa << '\n';
		p = p->next;
	}
}

int countgpa(node* p) {
	int s = 0;
	while (p) {
		if (p->data.gpa > 3.2f) ++s;
		p = p->next;
	}
	return s;
}

void sapxep(node* m) {
	for (node* p = m; p; p = p->next) {
		node* minn = p;
		for (node* q = p->next; q; q = q->next)
			if (q->data.gpa < minn->data.gpa) minn = q;
		if (minn != p) {
			sv tmp = p->data;
			p->data = minn->data;
			minn->data = tmp;
		}
	}
}

void chen(node*& m, const sv& x) {
	node* p = newnode(x);
	if (!m || x.gpa < m->data.gpa) {
		p->next = m;
		m = p;
		return;
	}
	node* n = m;
	while (n->next && n->next->data.gpa <= x.gpa) n = n->next;
	p->next = n->next;
	n->next = p;
}

int main() {
	node* f = NULL;
	node* l = NULL;

	int n;
	cout << "nhap so luong sinh vien: ";
	if (!(cin >> n) || n <= 0) {
		cout << "so luong khong hop le.\n";
		return 0;
	}
	for (int i = 0; i < n; ++i) {
		sv sv;
		cout << "nhap thong tin sinh vien thu " << i + 1 << ":\n";
		cout << "ho va ten: ";
		cin.ignore();
		getline(cin, sv.hoten);
		cout << "mssv: ";
		cin >> sv.mssv;
		cout << "nam sinh: ";
		cin >> sv.ns;
		cout << "gpa: ";
		cin >> sv.gpa;
		node* p = newnode(sv);
		if (!f) {
			f = l = p;
		}
		else {
			l->next = p;
			l = p;
		}
	}
	cout << "in danh sach" << endl;
	sv_display(f);
	cout << "so luong:" << count(f) << endl;
	cout << "so luong co gpa >3.2:" << countgpa(f) << endl;
	sapxep(f);
	cout << endl;

	sv svthem;
	cout << "nhap thong tin sinh vien co gpa 2.4 " << ":\n";
	cout << "ho va ten: ";
	cin.ignore();
	getline(cin, svthem.hoten);
	cout << "mssv: ";
	cin >> svthem.mssv;
	cout << "nam sinh: ";
	cin >> svthem.ns;
	svthem.gpa = 2.4;
	node* p = newnode(svthem);
	cout << "in danh sach sau khi them sinh vien gpa 2.4" << endl;
	sv_display(f);
	return 0;
}
