#include <iostream>
#include <vector>
#include <string>
#include <fcntl.h>
#include <unistd.h>

struct Node {
	char character;
	int freq;
	Node *L, *R;
	
	Node(char c, int f)
		: character(c)
		, freq(f)
		, L(nullptr)
		, R(nullptr)
	{
	}
};


struct Min_heap {
	int size;
	std::vector<Node*> array;

	Min_heap(int s)
		: size(s)
		, array(s)
	{
	}
};

typedef struct code {
	char k;
	int l;
	int code_arr[16];
	struct code* p;
} code;

typedef struct Tree {
	char g; int len;
	int dec;
	struct Tree* f;
	struct Tree* r;
} Tree;

void pop_node(Min_heap* heap);
void reorder(Min_heap* heap, int i);
void printnewtree(Tree* tree);

int k = 0;
code* rear = (code*)malloc(sizeof(code));
code* front = (code*)malloc(sizeof(code));


int convertBintoDec(int arr[], int size){

	int value = 0;
	int temp, i;
	int j = 0;
	for(i = (size-1); i > (-1); i--){
		temp = 1;
		if(arr[i] == 1){
			if(i == (size-1)){
				value = 1;
			}
			else{
				for(int n = 0; n < j ; n++){
					temp = temp * 2;
				}
				value = value + temp;
			}
		}
		j++;
	}
	return value;
}

void convertDectoBin(int (&bin)[], int dec, int len){

	for(int i = (len - 1); i > (-1); i--) {
		if (dec % 2 == 0) {
			bin[i] = 0;
		}
		else {
			bin[i] = 1;
		}
		
		dec = dec / 2;
	}

}

Min_heap* Build_heap(std::vector<char> arr, std::vector<int> freq, int heap_size) {

	int i;

	Min_heap* heap = new Min_heap(heap_size);


	for(i = 0; i < heap_size; i++){
		heap->array[i] = new Node(arr[i], freq[i]);
	}

	for (i = (heap->size - 2); i >= 0; --i) {
		reorder(heap, i);
	}

	return heap;
}

struct Node* Get_min(Min_heap* Min_heap) {
	
	Node* i = Min_heap->array[0];

	pop_node(Min_heap);

	return i;

}

void reorder(Min_heap* heap, int i){

	int smallest = i;
	int left = i + 1;
	int right = i + 2;
	
	if (left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq)
		smallest = left;

	if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq)
		smallest = right;

	if (smallest != i) {
		Node* temp = heap->array[i];
		heap->array[i] = heap->array[smallest];
		heap->array[smallest] = temp;
		reorder(heap, smallest);
	}
}

void pop_node(Min_heap* heap) {

	for (int i = 0; i < (heap->size - 1); i++) {
		heap->array[i] = heap->array[i+1];
	}

	heap->size = heap->size-1;

}

void add_node(Min_heap* heap, Node* node) {

	heap->size = heap->size+1;
	heap->array[heap->size-1] = node;

	for (int i = (heap->size - 1); i >= 0; --i) {
		reorder(heap, i);
	}
}

struct Node* MakeHuffmanTree(Min_heap* heap) {

	Node *L, *R, *top;
	while (heap->size != 1) {
		L = Get_min(heap);
		R = Get_min(heap);
		top = new Node(NULL, L->freq + R->freq);
		top->L = L;
		top->R = R;
		add_node(heap, top);
	}
	return top;
}


void print_heap(Min_heap heap) {

	for (int i = 0; i < heap.size; i++) {
		std::cout << heap.array[i]->character << " " << heap.array[i]->freq << " ";
	}
}

void print_tree(Node* node, std::string str) {
	
	if ( node->character != NULL){
		std::cout << node->character << " " << str << " ";
	}

	if (node->L == nullptr && node->R == nullptr) return;

	if (node->L != nullptr)
		print_tree(node->L, str + '0');
	
	if (node->R != nullptr)
		print_tree(node->R, str + '1');
}

void make_txt(char text[]){

	int txt_file = open("txt_file.txt", O_CREAT | O_WRONLY, 0644);
	if(txt_file < 0) return;

	write(txt_file, text, 12);

	fsync(txt_file);
	close(txt_file);
}	

void read_print_txt(std::vector<char>* arr, std::vector<int>* freq, int txt_file) {

	lseek(txt_file, 0, SEEK_SET);

	/*char buffer[size];
	read(txt_file, buffer, size);
	//std::cout << "message: " << buffer << '\n';

	close(txt_file);

	int in_vec, vec_size;
	for (int i = 0; i < size; ++i) {
		vec_size = freq->size();
		in_vec = 0;
		
		for (int j = 0; j < vec_size; ++j){
			if( buffer[i] == (*arr)[j] ){
				in_vec = 1;
				(*freq)[j] = freq->at(j) + 1;
			}
		}
		

		if(in_vec == 0) {
			arr->push_back(buffer[i]);
			freq->push_back(1);
		}
	}*/

	char a;
	int in_vec, vec_size = 0;
	while(read(txt_file, &a, sizeof(char)) != 0){
		in_vec = 0;
		for (int i = 0; i< vec_size; i++){
			if(a == (*arr)[i]){
				in_vec = 1;
				(*freq)[i] = freq->at(i) + 1;
			}
		}
		if(in_vec == 0) {
			arr->push_back(a);
			freq->push_back(1);
			vec_size++;
		}
	
	}

	close(txt_file);
}

void print_file(int file, struct Node* tree, int t[], int top) {

	//code* rear = (code*)malloc(sizeof(code));
	if (tree->L != nullptr) {
		t[top] = 0;
		print_file(file, tree->L, t, top + 1);
	}
	if (tree->R != nullptr) {
		t[top] = 1;
		print_file(file, tree->R, t, top + 1);
	}

	if (tree->character != NULL) {
		code* data = (code*)malloc(sizeof(code));
		Tree* _tree = (Tree*)malloc(sizeof(Tree));
		data->p = NULL;
		data->k = tree->character;
		_tree->g = tree->character;
		write(file, &_tree->g, sizeof(char));
		for (int i = 0; i < top; i++) {
			data->code_arr[i] = t[i];
		}
		_tree->len = top;
		write(file, &_tree->len, 1);
		_tree->dec = convertBintoDec(data->code_arr, top);
		write(file, &_tree->dec, 3);
		data->l = top;
		data->p = NULL;
		if (k == 0){
			rear = data;
			front = rear;
			//std::cout << "front: " << front->k << " ";
			//rear = rear->p;
			k++;
		}
		else {
			//std::cout << "other " << data->k << " ";
			//rear = data;
			//rear = rear->p;
			rear->p = data;

			//std::cout << rear->k << " ";

			rear = rear->p;
		}
		
		//std::cout << rear->k;

	}
	
	//rear = front;
	//std::cout << front->l << " num ";
	//while(rear != NULL) {
        //       std::cout << rear->k << " ";
        //        rear = rear->p;
        //}
	
}

void compress(int f1, int f2) {

	char n;
	unsigned char a = 0;
	int h = 0, i;

	code* rear = front;
	lseek(f1, 0 , SEEK_SET);
	lseek(f2, 0, SEEK_END);
	while(read(f1, &n, sizeof(char)) != 0) {
		rear = front;
		while (rear->k != n && rear->p != NULL) {
			rear = rear->p;
		}
		//std::cout << rear->k;
		if (rear->k == n) {
			for (i = 0; i < rear->l; i++) {
				if (h < 7) {
					if (rear->code_arr[i] == 1) {
						a++;
						a = a << 1;
						h++;
					}
					else if (rear->code_arr[i] == 0) {
						a = a << 1;
						h++;
					}
				}
				else if (h == 7) {
					if (rear->code_arr[i] == 1) {
						a++;
						h = 0;
					}
					else {
						h = 0;
					}
					write(f2, &a, sizeof(char));
					a = 0;
				}
			}
		}
	}
	for (i = 0; i < 7 - h; i++) {
		a = a << 1;
	}
	write(f2, &a, sizeof(char));
}

void getCode(int file, Tree* t) {
	read(file, &t->g, sizeof(char));
	read(file, &t->len, 1);
	read(file, &t->dec, 3);
}

void remakeTree(int file, int size, Tree* tree) {

	int i = 0, j, k;
	Tree* tree_temp = tree;
	tree->f = nullptr;
	tree->r = nullptr;
	Tree* t = (Tree*)malloc(sizeof(Tree));
	t->f = nullptr;
	t->r = nullptr;
	for (k = 0; k < size; k++) {

		getCode(file, t);
		int bin[32];
		for (i = 0; i < 32; i++){
			bin[i] = 0;
		}
		convertDectoBin(bin, t->dec, t->len);

		for (j = 0; j < t->len; j++){

			if(bin[j] == 0){
				if (tree_temp->f == nullptr){
					tree_temp->f = (Tree*)malloc(sizeof(Tree));
				}
				tree_temp = tree_temp->f;
			}
			else if(bin[j] == 1) {
				if (tree_temp->r == nullptr) {
					tree_temp->r = (Tree*)malloc(sizeof(Tree));
				}
				tree_temp = tree_temp->r;
			}
		}

		tree_temp->g = t->g;
		tree_temp->len = t->len;
		tree_temp->dec = t->dec;
		tree_temp->f = nullptr;
		tree_temp->r = nullptr;
		tree_temp = tree;
	}
}

void printnewtree(Tree* tree) {

	if (tree->len != 0)
		std::cout << tree->g << " " << tree->dec << " ";

	if (tree->f != nullptr)
		printnewtree(tree->f);

	if (tree->r != nullptr)
		printnewtree(tree->r);


}

void Decompress(int f1, int f2, Tree* tree, int f) {

	int bin[8], i, k = 0;
	unsigned char a;
	Tree* tree_temp = tree;
	read(f1, &a, sizeof(char));
	convertDectoBin(bin, a, 8);

	for (i = 0; i < 8 && k < f; i++) {

		if(tree_temp->f != nullptr && tree_temp->r != nullptr) {
			if(i != 7) {
				if (bin[i] == 0) {
					tree_temp = tree_temp->f;
				}
				if (bin[i] == 1) {
					tree_temp = tree_temp->r;
				}
			}
			else {
				if (bin[i] == 0) {
                                        tree_temp = tree_temp->f;
                                }
                                if (bin[i] == 1) {
                                        tree_temp = tree_temp->r;
                                }
				if (read(f1, &a, sizeof(char)) != 0) {
					convertDectoBin(bin, a, 8);
					i = -1;
				}
				else break;
			}
		}
		else {
			write(f2, &tree_temp->g, sizeof(char));
			k++;
			tree_temp = tree;
			i--;
		}
	}
}

void free_tree(Tree* tree) {

	if(tree->f != nullptr) {
		free_tree(tree->f);
	}
	if(tree->r != nullptr) {
		free_tree(tree->r);
	}
	free(tree);

}

void free_list(code* front) {

	if (front->p != NULL) {
		free_list(front->p);
	}
	free(front);

}

void delete_node(Node* node) {
	std::cout << "test ";

	if(node->R != nullptr){
		delete_node(node->R);
	}
	if(node->L != nullptr){
		delete_node(node->L);
	}
	delete(node);

}

int main() {

	/*std::vector<char> arr = {'a', 'b', 'c', 'd', 'e'};
	std::vector<int> freq = {1, 4, 5, 2, 3};

	int arrr[4] = {1,0,1,1};
	int topp = 4;
	int arrrr[4] = {0,0,0,0};

	int value = convertBintoDec(arrr,topp);

	std::cout << value << std::endl;

	convertDectoBin(arrrr, value, 4);

	for(int i = 0; i < 4; i++) {
		std::cout << arrrr[i];
	}
	std::cout << std::endl;

	Min_heap heap = *Build_heap(arr, freq, 5);

	print_heap(heap);

	Get_min(&heap);
	
	print_heap(heap);

	Node node('f', 1);
	add_node(&heap, &node);
	print_heap(heap);

	std::string str;
	Node* tree_node = MakeHuffmanTree(&heap);
	print_tree(tree_node, str);
	*/
	//delete_node(tree_node);

	char txt_data[] = "hello world.";
	make_txt(txt_data);
	
	std::cout << "test1 ";

	int txt_file = open("bible.txt", O_RDONLY);
	std::vector<char> characters;
	std::vector<int> frequency;
	lseek(txt_file, 0, SEEK_SET);

	std::cout << "test2 ";
	read_print_txt(&characters, &frequency, txt_file);

	int tree_size = characters.size();

	std::cout << tree_size;

	Min_heap test_heap = *Build_heap(characters, frequency, frequency.size());
	print_heap(test_heap);
	
	std::string test_str;
	Node* test_tree = MakeHuffmanTree(&test_heap);
	
	std::cout << "end heap" << std::endl;
	print_tree(test_tree, test_str);

	//code* front = (code*)malloc(sizeof(code));
	int journal = open("in_test.txt", O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);
	int t[32]= {0};
	int top = 0;

	std::cout << "before read.";

	int read_file = open("bible.txt", O_RDONLY);

        lseek(read_file, 0 ,SEEK_SET);
        off_t file_size = lseek(read_file, 0, SEEK_END);
        unsigned int f_size = (int)file_size;
        lseek(read_file, 0, SEEK_SET);

	std::cout << "before size writing,";

	write(journal, &f_size, sizeof(int));
	write(journal, &tree_size, sizeof(int));

	print_file(journal, test_tree, t, top);

	std::cout << front->k;

	compress(read_file, journal);

	std::cout << "test3 ";

	f_size = 0;
	tree_size = 0;
	
	fsync(journal);
	close(journal);
	close(read_file);
	
	Tree* tree = (Tree*)malloc(sizeof(Tree));
	int new_tree = open("in_test.txt", O_RDONLY);

	read(new_tree, &f_size, sizeof(int));
	read(new_tree, &tree_size, sizeof(int));

	remakeTree(new_tree, tree_size, tree);

	std::cout << std::endl << "print tree from compressed file" << std::endl;
        printnewtree(tree);

	int file_out = open("out_test.txt", O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);

	Decompress(new_tree, file_out, tree, f_size);

	//std::cout << std::endl << "print tree from compressed file" << std::endl;
	//printnewtree(tree);
	close(new_tree);
	close(file_out);

	
	free_list(front);
	free_tree(tree);
	
	return 0;
}

