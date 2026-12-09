package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type DynArray struct {
	data []int
}

func (a *DynArray) MPUSH(v int) {
	a.data = append(a.data, v)
}

func (a *DynArray) MGET(i int) int {
	if i < 0 || i >= len(a.data) {
		return 0
	}
	return a.data[i]
}

func (a *DynArray) MDEL(i int) {
	if i < 0 || i >= len(a.data) {
		return
	}
	a.data = append(a.data[:i], a.data[i+1:]...)
}

func (a *DynArray) MINSERT(i int, v int) {
	if i < 0 || i > len(a.data) {
		return
	}
	a.data = append(a.data, 0)
	copy(a.data[i+1:], a.data[i:])
	a.data[i] = v
}

func (a *DynArray) MREPLACE(i int, v int) {
	if i < 0 || i >= len(a.data) {
		return
	}
	a.data[i] = v
}

func (a *DynArray) MLENGTH() int {
	return len(a.data)
}

func (a *DynArray) MPRINT() {
	for _, v := range a.data {
		fmt.Printf("%d ", v)
	}
	fmt.Println()
}

func (a *DynArray) MSERIALIZE() string {
	parts := make([]string, len(a.data))
	for i, v := range a.data {
		parts[i] = strconv.Itoa(v)
	}
	return strings.Join(parts, " ")
}

type Node struct {
	value int
	next  *Node
}

type FList struct {
	head *Node
}

func (l *FList) FPUSH_FRONT(v int) {
	n := &Node{value: v, next: l.head}
	l.head = n
}

func (l *FList) FPUSH_BACK(v int) {
	n := &Node{value: v}
	if l.head == nil {
		l.head = n
		return
	}
	cur := l.head
	for cur.next != nil {
		cur = cur.next
	}
	cur.next = n
}

func (l *FList) FINSERT_AFTER(target, v int) {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil {
		return
	}
	n := &Node{value: v, next: cur.next}
	cur.next = n
}

func (l *FList) FINSERT_BEFORE(target, v int) {
	if l.head == nil {
		return
	}
	if l.head.value == target {
		l.FPUSH_FRONT(v)
		return
	}
	cur := l.head
	for cur.next != nil && cur.next.value != target {
		cur = cur.next
	}
	if cur.next == nil {
		return
	}
	n := &Node{value: v, next: cur.next}
	cur.next = n
}

func (l *FList) FPOP_FRONT() {
	if l.head == nil {
		return
	}
	l.head = l.head.next
}

func (l *FList) FPOP_BACK() {
	if l.head == nil {
		return
	}
	if l.head.next == nil {
		l.head = nil
		return
	}
	cur := l.head
	for cur.next.next != nil {
		cur = cur.next
	}
	cur.next = nil
}

func (l *FList) FDEL_AFTER(target int) {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil || cur.next == nil {
		return
	}
	cur.next = cur.next.next
}

func (l *FList) FDEL_BEFORE(target int) {
	if l.head == nil || l.head.value == target {
		return
	}
	if l.head.next != nil && l.head.next.value == target {
		l.FPOP_FRONT()
		return
	}
	cur := l.head
	for cur.next != nil && cur.next.next != nil && cur.next.next.value != target {
		cur = cur.next
	}
	if cur.next == nil || cur.next.next == nil {
		return
	}
	cur.next = cur.next.next
}

func (l *FList) FDEL_BY_VALUE(v int) {
	if l.head == nil {
		return
	}
	if l.head.value == v {
		l.FPOP_FRONT()
		return
	}
	cur := l.head
	for cur.next != nil && cur.next.value != v {
		cur = cur.next
	}
	if cur.next == nil {
		return
	}
	cur.next = cur.next.next
}

func (l *FList) FFIND(v int) bool {
	cur := l.head
	for cur != nil {
		if cur.value == v {
			return true
		}
		cur = cur.next
	}
	return false
}

func (l *FList) FPRINT() {
	cur := l.head
	for cur != nil {
		fmt.Printf("%d ", cur.value)
		cur = cur.next
	}
	fmt.Println()
}

func (l *FList) printRec(cur *Node) {
	if cur == nil {
		return
	}
	fmt.Printf("%d ", cur.value)
	l.printRec(cur.next)
}

func (l *FList) FPRINT_REC() {
	l.printRec(l.head)
	fmt.Println()
}

func (l *FList) printReverse(cur *Node) {
	if cur == nil {
		return
	}
	l.printReverse(cur.next)
	fmt.Printf("%d ", cur.value)
}

func (l *FList) FPRINT_REVERSE() {
	l.printReverse(l.head)
	fmt.Println()
}

func (l *FList) MSERIALIZE() string {
	var parts []string
	cur := l.head
	for cur != nil {
		parts = append(parts, strconv.Itoa(cur.value))
		cur = cur.next
	}
	return strings.Join(parts, " ")
}

type DNode struct {
	value int
	prev  *DNode
	next  *DNode
}

type DList struct {
	head *DNode
	tail *DNode
}

func (l *DList) LPUSH_FRONT(v int) {
	n := &DNode{value: v, next: l.head}
	if l.head != nil {
		l.head.prev = n
	} else {
		l.tail = n
	}
	l.head = n
}

func (l *DList) LPUSH_BACK(v int) {
	n := &DNode{value: v, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	} else {
		l.head = n
	}
	l.tail = n
}

func (l *DList) LINSERT_AFTER(target, v int) {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil {
		return
	}
	n := &DNode{value: v, prev: cur, next: cur.next}
	if cur.next != nil {
		cur.next.prev = n
	} else {
		l.tail = n
	}
	cur.next = n
}

func (l *DList) LINSERT_BEFORE(target, v int) {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil {
		return
	}
	n := &DNode{value: v, prev: cur.prev, next: cur}
	if cur.prev != nil {
		cur.prev.next = n
	} else {
		l.head = n
	}
	cur.prev = n
}

func (l *DList) LPOP_FRONT() {
	if l.head == nil {
		return
	}
	l.head = l.head.next
	if l.head != nil {
		l.head.prev = nil
	} else {
		l.tail = nil
	}
}

func (l *DList) LPOP_BACK() {
	if l.tail == nil {
		return
	}
	l.tail = l.tail.prev
	if l.tail != nil {
		l.tail.next = nil
	} else {
		l.head = nil
	}
}

func (l *DList) LDEL_AFTER(target int) {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil || cur.next == nil {
		return
	}
	t := cur.next
	cur.next = t.next
	if t.next != nil {
		t.next.prev = cur
	} else {
		l.tail = cur
	}
}

func (l *DList) LDEL_BEFORE(target int) {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil || cur.prev == nil {
		return
	}
	t := cur.prev
	cur.prev = t.prev
	if t.prev != nil {
		t.prev.next = cur
	} else {
		l.head = cur
	}
}

func (l *DList) LDEL_BY_VALUE(v int) {
	cur := l.head
	for cur != nil && cur.value != v {
		cur = cur.next
	}
	if cur == nil {
		return
	}
	if cur.prev != nil {
		cur.prev.next = cur.next
	} else {
		l.head = cur.next
	}
	if cur.next != nil {
		cur.next.prev = cur.prev
	} else {
		l.tail = cur.prev
	}
}

func (l *DList) LFIND(v int) bool {
	cur := l.head
	for cur != nil {
		if cur.value == v {
			return true
		}
		cur = cur.next
	}
	return false
}

func (l *DList) LPRINT() {
	cur := l.head
	for cur != nil {
		fmt.Printf("%d ", cur.value)
		cur = cur.next
	}
	fmt.Println()
}

func (l *DList) LPRINT_REVERSE() {
	cur := l.tail
	for cur != nil {
		fmt.Printf("%d ", cur.value)
		cur = cur.prev
	}
	fmt.Println()
}

func (l *DList) MSERIALIZE() string {
	var parts []string
	cur := l.head
	for cur != nil {
		parts = append(parts, strconv.Itoa(cur.value))
		cur = cur.next
	}
	return strings.Join(parts, " ")
}

type Stack struct {
	data DynArray
}

func (s *Stack) SPUSH(v int) {
	s.data.MPUSH(v)
}

func (s *Stack) SPOP() int {
	if s.data.MLENGTH() == 0 {
		return 0
	}
	v := s.data.MGET(s.data.MLENGTH() - 1)
	s.data.MDEL(s.data.MLENGTH() - 1)
	return v
}

func (s *Stack) SPRINT() {
	for i := s.data.MLENGTH() - 1; i >= 0; i-- {
		fmt.Printf("%d ", s.data.MGET(i))
	}
	fmt.Println()
}

func (s *Stack) MSERIALIZE() string {
	return s.data.MSERIALIZE()
}

type Queue struct {
	data DynArray
}

func (q *Queue) QPUSH(v int) {
	q.data.MPUSH(v)
}

func (q *Queue) QPOP() int {
	if q.data.MLENGTH() == 0 {
		return 0
	}
	v := q.data.MGET(0)
	q.data.MDEL(0)
	return v
}

func (q *Queue) QPRINT() {
	for i := 0; i < q.data.MLENGTH(); i++ {
		fmt.Printf("%d ", q.data.MGET(i))
	}
	fmt.Println()
}

func (q *Queue) MSERIALIZE() string {
	return q.data.MSERIALIZE()
}

func findInFile(path, structKey string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		return "nothing"
	}
	parts := strings.Split(string(data), ";")
	for _, line := range parts {
		line = strings.TrimSpace(line)
		if line == "" {
			continue
		}
		if line == structKey {
			return line
		}
		if strings.HasPrefix(line, structKey+" ") {
			return line
		}
	}
	return "nothing"
}

func firstTwo(stroke, structName string) string {
	fields := strings.Fields(stroke)
	if len(fields) < 2 {
		return structName
	}
	return structName + " " + fields[1]
}

func saveLine(path, prefix, name, serialized string) {
	data, err := os.ReadFile(path)
	all := ""
	if err == nil {
		all = string(data)
	}

	key := prefix + " " + name
	var newLine string
	if serialized == "" {
		newLine = key + ";"
	} else {
		newLine = key + " " + serialized + ";"
	}

	pos := -1
	idx1 := strings.Index(all, key+" ")
	idx2 := strings.Index(all, key+";")
	if idx1 != -1 && (idx2 == -1 || idx1 < idx2) {
		pos = idx1
	} else if idx2 != -1 {
		pos = idx2
	}

	if pos == -1 {
		all += newLine
	} else {
		end := strings.Index(all[pos:], ";")
		if end != -1 {
			end += pos
			all = all[:pos] + newLine + all[end+1:]
		}
	}

	os.WriteFile(path, []byte(all), 0644)
}

type Storage struct {
	arrays map[string]*DynArray
	lists  map[string]*FList
	dlists map[string]*DList
	stacks map[string]*Stack
	queues map[string]*Queue
}

func NewStorage() *Storage {
	return &Storage{
		arrays: make(map[string]*DynArray),
		lists:  make(map[string]*FList),
		dlists: make(map[string]*DList),
		stacks: make(map[string]*Stack),
		queues: make(map[string]*Queue),
	}
}

func parseArray(line string) *DynArray {
	arr := &DynArray{}
	if line == "nothing" {
		return arr
	}
	fields := strings.Fields(line)
	if len(fields) < 3 {
		return arr
	}
	for i := 2; i < len(fields); i++ {
		v, _ := strconv.Atoi(fields[i])
		arr.MPUSH(v)
	}
	return arr
}

func (s *Storage) handleArray(path, query, line string) {
	arr := parseArray(line)
	fields := strings.Fields(query)
	if len(fields) < 2 {
		return
	}
	cmd := fields[0]
	name := fields[1]

	switch cmd {
	case "MCREATE":
		saveLine(path, "MARRAY", name, "")
	case "MPUSH":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			arr.MPUSH(v)
			saveLine(path, "MARRAY", name, arr.MSERIALIZE())
		}
	case "MGET":
		if len(fields) >= 3 {
			idx, _ := strconv.Atoi(fields[2])
			if idx < 0 || idx >= arr.MLENGTH() {
				fmt.Println("размер указан некорректно")
			} else {
				fmt.Println(arr.MGET(idx))
			}
		}
	case "MDEL":
		if len(fields) >= 3 {
			idx, _ := strconv.Atoi(fields[2])
			if idx < 0 || idx >= arr.MLENGTH() {
				fmt.Println("размер указан некорректно")
			} else {
				arr.MDEL(idx)
				saveLine(path, "MARRAY", name, arr.MSERIALIZE())
			}
		}
	case "MINSERT":
		if len(fields) >= 4 {
			idx, _ := strconv.Atoi(fields[2])
			v, _ := strconv.Atoi(fields[3])
			arr.MINSERT(idx, v)
			saveLine(path, "MARRAY", name, arr.MSERIALIZE())
		}
	case "MREPLACE":
		if len(fields) >= 4 {
			idx, _ := strconv.Atoi(fields[2])
			v, _ := strconv.Atoi(fields[3])
			arr.MREPLACE(idx, v)
			saveLine(path, "MARRAY", name, arr.MSERIALIZE())
		}
	case "MLEN":
		fmt.Println(arr.MLENGTH())
	case "MPRINT":
		arr.MPRINT()
	}

	arr.MPRINT()
}

func parseList(line string) *FList {
	lst := &FList{}
	if line == "nothing" {
		return lst
	}
	fields := strings.Fields(line)
	if len(fields) < 3 {
		return lst
	}
	for i := 2; i < len(fields); i++ {
		v, _ := strconv.Atoi(fields[i])
		lst.FPUSH_BACK(v)
	}
	return lst
}

func (s *Storage) handleList(path, query, line string) {
	lst := parseList(line)
	fields := strings.Fields(query)
	if len(fields) < 2 {
		return
	}
	cmd := fields[0]
	name := fields[1]

	switch cmd {
	case "FCREATE":
		saveLine(path, "FLIST", name, "")
	case "FPUSH_FRONT":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.FPUSH_FRONT(v)
			saveLine(path, "FLIST", name, lst.MSERIALIZE())
		}
	case "FPUSH_BACK":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.FPUSH_BACK(v)
			saveLine(path, "FLIST", name, lst.MSERIALIZE())
		}
	case "FINSERT_BEFORE":
		if len(fields) >= 4 {
			t, _ := strconv.Atoi(fields[2])
			v, _ := strconv.Atoi(fields[3])
			lst.FINSERT_BEFORE(t, v)
			saveLine(path, "FLIST", name, lst.MSERIALIZE())
		}
	case "FINSERT_AFTER":
		if len(fields) >= 4 {
			t, _ := strconv.Atoi(fields[2])
			v, _ := strconv.Atoi(fields[3])
			lst.FINSERT_AFTER(t, v)
			saveLine(path, "FLIST", name, lst.MSERIALIZE())
		}
	case "FPOP_FRONT":
		lst.FPOP_FRONT()
		saveLine(path, "FLIST", name, lst.MSERIALIZE())
	case "FPOP_BACK":
		lst.FPOP_BACK()
		saveLine(path, "FLIST", name, lst.MSERIALIZE())
	case "FDEL_BEFORE":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.FDEL_BEFORE(v)
			saveLine(path, "FLIST", name, lst.MSERIALIZE())
		}
	case "FDEL_AFTER":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.FDEL_AFTER(v)
			saveLine(path, "FLIST", name, lst.MSERIALIZE())
		}
	case "FDEL_BY_VALUE":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.FDEL_BY_VALUE(v)
			saveLine(path, "FLIST", name, lst.MSERIALIZE())
		}
	case "FFIND":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			if lst.FFIND(v) {
				fmt.Println("true")
			} else {
				fmt.Println("false")
			}
		}
	case "FPRINT":
		lst.FPRINT()
	case "FPRINT_REC":
		lst.FPRINT_REC()
	case "FPRINT_REVERSE":
		lst.FPRINT_REVERSE()
	}

	lst.FPRINT()
}

func parseDList(line string) *DList {
	lst := &DList{}
	if line == "nothing" {
		return lst
	}
	fields := strings.Fields(line)
	if len(fields) < 3 {
		return lst
	}
	for i := 2; i < len(fields); i++ {
		v, _ := strconv.Atoi(fields[i])
		lst.LPUSH_BACK(v)
	}
	return lst
}

func (s *Storage) handleDList(path, query, line string) {
	lst := parseDList(line)
	fields := strings.Fields(query)
	if len(fields) < 2 {
		return
	}
	cmd := fields[0]
	name := fields[1]

	switch cmd {
	case "LCREATE":
		saveLine(path, "DLIST", name, "")
	case "LPUSH_FRONT":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.LPUSH_FRONT(v)
			saveLine(path, "DLIST", name, lst.MSERIALIZE())
		}
	case "LPUSH_BACK":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.LPUSH_BACK(v)
			saveLine(path, "DLIST", name, lst.MSERIALIZE())
		}
	case "LINSERT_BEFORE":
		if len(fields) >= 4 {
			t, _ := strconv.Atoi(fields[2])
			v, _ := strconv.Atoi(fields[3])
			lst.LINSERT_BEFORE(t, v)
			saveLine(path, "DLIST", name, lst.MSERIALIZE())
		}
	case "LINSERT_AFTER":
		if len(fields) >= 4 {
			t, _ := strconv.Atoi(fields[2])
			v, _ := strconv.Atoi(fields[3])
			lst.LINSERT_AFTER(t, v)
			saveLine(path, "DLIST", name, lst.MSERIALIZE())
		}
	case "LPOP_FRONT":
		lst.LPOP_FRONT()
		saveLine(path, "DLIST", name, lst.MSERIALIZE())
	case "LPOP_BACK":
		lst.LPOP_BACK()
		saveLine(path, "DLIST", name, lst.MSERIALIZE())
	case "LDEL_BEFORE":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.LDEL_BEFORE(v)
			saveLine(path, "DLIST", name, lst.MSERIALIZE())
		}
	case "LDEL_AFTER":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.LDEL_AFTER(v)
			saveLine(path, "DLIST", name, lst.MSERIALIZE())
		}
	case "LDEL_BY_VALUE":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			lst.LDEL_BY_VALUE(v)
			saveLine(path, "DLIST", name, lst.MSERIALIZE())
		}
	case "LFIND":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			if lst.LFIND(v) {
				fmt.Println("true")
			} else {
				fmt.Println("false")
			}
		}
	case "LPRINT":
		lst.LPRINT()
	case "LPRINT_REVERSE":
		lst.LPRINT_REVERSE()
	}

	lst.LPRINT()
}

func parseStack(line string) *Stack {
	s := &Stack{}
	if line == "nothing" {
		return s
	}
	fields := strings.Fields(line)
	if len(fields) < 3 {
		return s
	}
	for i := 2; i < len(fields); i++ {
		v, _ := strconv.Atoi(fields[i])
		s.SPUSH(v)
	}
	return s
}

func (s *Storage) handleStack(path, query, line string) {
	st := parseStack(line)
	fields := strings.Fields(query)
	if len(fields) < 2 {
		return
	}
	cmd := fields[0]
	name := fields[1]

	switch cmd {
	case "SCREATE":
		saveLine(path, "STACK", name, "")
	case "SPUSH":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			st.SPUSH(v)
			saveLine(path, "STACK", name, st.MSERIALIZE())
		}
	case "SPOP":
		fmt.Println(st.SPOP())
		saveLine(path, "STACK", name, st.MSERIALIZE())
	case "SPRINT":
		st.SPRINT()
	}

	st.SPRINT()
}

func parseQueue(line string) *Queue {
	q := &Queue{}
	if line == "nothing" {
		return q
	}
	fields := strings.Fields(line)
	if len(fields) < 3 {
		return q
	}
	for i := 2; i < len(fields); i++ {
		v, _ := strconv.Atoi(fields[i])
		q.QPUSH(v)
	}
	return q
}

func (s *Storage) handleQueue(path, query, line string) {
	q := parseQueue(line)
	fields := strings.Fields(query)
	if len(fields) < 2 {
		return
	}
	cmd := fields[0]
	name := fields[1]

	switch cmd {
	case "QCREATE":
		saveLine(path, "QUEUE", name, "")
	case "QPUSH":
		if len(fields) >= 3 {
			v, _ := strconv.Atoi(fields[2])
			q.QPUSH(v)
			saveLine(path, "QUEUE", name, q.MSERIALIZE())
		}
	case "QPOP":
		fmt.Println(q.QPOP())
		saveLine(path, "QUEUE", name, q.MSERIALIZE())
	case "QPRINT":
		q.QPRINT()
	}

	q.QPRINT()
}

func main() {
	var file, query string
	args := os.Args[1:]
	for i := 0; i < len(args); i++ {
		if args[i] == "--file" && i+1 < len(args) {
			file = args[i+1]
			i++
		} else if args[i] == "--query" && i+1 < len(args) {
			query = args[i+1]
			i++
		}
	}

	if file == "" || query == "" {
		return
	}

	db := NewStorage()
	switch query[0] {
	case 'M':
		key := firstTwo(query, "MARRAY")
		line := findInFile(file, key)
		db.handleArray(file, query, line)
	case 'F':
		key := firstTwo(query, "FLIST")
		line := findInFile(file, key)
		db.handleList(file, query, line)
	case 'L':
		key := firstTwo(query, "DLIST")
		line := findInFile(file, key)
		db.handleDList(file, query, line)
	case 'S':
		key := firstTwo(query, "STACK")
		line := findInFile(file, key)
		db.handleStack(file, query, line)
	case 'Q':
		key := firstTwo(query, "QUEUE")
		line := findInFile(file, key)
		db.handleQueue(file, query, line)
	}
}