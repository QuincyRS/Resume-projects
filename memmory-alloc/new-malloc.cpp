#include<stdio.h>
#include<unistd.h>
#include<sys/mman.h>

typedef struct Block *meta_ptr;

struct Block {
	size_t size;
	meta_ptr next;
	meta_ptr prev;
	bool free;
	bool is_mmap;
	void *ptr;
	char data[1];
};

const size_t META_BLOCK_SIZE = 40;
const size_t MMAP_THRESH = 128 * 1024;
meta_ptr base = NULL;

meta_ptr request_space(meta_ptr last, size_t size) {
	printf("request_space\n");

	meta_ptr new_break, old_break;
	printf("start:%p\n", sbrk(0));
	old_break = (meta_ptr)sbrk(0);
	printf("size:%d\n", size);
	new_break = (meta_ptr)sbrk(META_BLOCK_SIZE + size);
	printf("finish:%p\n", sbrk(0));
	if (new_break == (void *)-1) {
		printf("fail new block");
		return NULL;
	}

	old_break->size = size;
	old_break->free = false;
	old_break->next = NULL;
	old_break->prev = NULL;

	printf("break ptr old: %p\n", old_break->ptr);

	old_break->ptr = old_break->data;

	printf("break ptr: %p\n", old_break->ptr);

	if (last) {
		printf("new_block_last\n");
		last->next = old_break;
	}

	return (old_break);
}

meta_ptr find_free_block(meta_ptr last, size_t size) {
	printf("find_free_block\n");
	meta_ptr b = base;

	while (b && !(b->free && b->size >= size)) {
		printf("check ");
		last = b;
		b = b->next;
	}
	printf("\n");
	return b;
}

void split_block(meta_ptr block, size_t size) {

	printf("split_block\n");
	meta_ptr new_block;
	new_block = (meta_ptr)block->data + size;
	new_block->size = block->size = size - META_BLOCK_SIZE;
	new_block->next = block->next;
	new_block->free = true;
	new_block->is_mmap = false;
	new_block->ptr = new_block->data;
	new_block->prev = block;
	block->next = new_block;
	block->size = size;
	if (new_block->next) {
		new_block->next->prev = new_block;
	}
}

void *new_malloc(size_t size) {

	meta_ptr block, last;

	if (size == 0) {
		return NULL;
	}

	size = (((((size)-1) >> 2) << 2) +4);

	if (size >= MMAP_THRESH) {
		void *ptr = mmap(NULL, size + META_BLOCK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

		if (ptr == MAP_FAILED) {
			return NULL;
		}

		block = (struct Block *)ptr;

		block->size = size;
		block->next = NULL;
		block->prev = NULL;
		block->free = false;
		block->is_mmap = true;
	}
	else {
		if (base) {
			printf("base is real\n");
			last = base;
			block = find_free_block(last, size);
			if (block) {
				if (block->size - size >= (META_BLOCK_SIZE + 4)) {
					split_block(block, size);
				}
				block->free = false;
			}
			else {
				block = request_space(last, size);
				if (!block) {
					return NULL;
				}
			}
		}
		else {
			printf("new_block\n");
			block = request_space(NULL, size);
			if (!block) {
				return NULL;
			}
			base = block;
		}
	}

	printf("malloc block addr: %p block->ptr: %p\n", block, block->ptr);

	return block->data;
}

meta_ptr merge_block(meta_ptr block) {
	printf("merge_block\n");

	if (block->next && block->next->free) {
		block->size += META_BLOCK_SIZE + block->next->size;
		block->next = block->next->next;
	}
	if (block->next) {
		block->next->prev = block;
	}
	return block;
}

meta_ptr get_block_addr(void *p) {
	printf("get_block p: %p\n", p);
	char *tmp = (char*) p;
	printf("%d ", tmp);
	tmp = tmp - META_BLOCK_SIZE;
	printf("%d\n", tmp);
	p = (void*)tmp;
	printf("new p: %p\n", p);
	return ((meta_ptr)p);
}

int is_addr_valid(void *p) {
	if (base) {
		printf("free_base_real p:%p b:%p s:%p\n", p, base, sbrk(0));
		if ((p > base && p < sbrk(0))) {
			printf("addr real: %p == %p\n",get_block_addr(p)->ptr, p);
			return ((p == get_block_addr(p)->ptr));
		}
	}
	else if(get_block_addr(p)->is_mmap == true){
		return 1;
	}
	return 0;
}

void new_free(void* ptr) {
	printf("free_start\n");
	if (is_addr_valid(ptr)) {
		printf("free_valid_addr\n");
		meta_ptr block = get_block_addr(ptr);
		printf("block_get: %p\n", block->ptr);
		if (block->is_mmap) {
			printf("free_is_mmap\n");
			munmap(block, block->size + META_BLOCK_SIZE);
		}
		else {
			block->free = true;
			if (block->prev && block->prev->free) {
				block = merge_block(block->prev);
			}
			if (block->next) {
				block = merge_block(block);
			}
			else {
				printf("free_last_block\n");
				if (block->prev) {
					block->prev->next = NULL;
				}
				else {
					base = NULL;
				}
				printf("free addr before: %p", sbrk(0));
				sbrk( -1 * (block->size + META_BLOCK_SIZE));
				printf("free addr after: %p", sbrk(0));
			}
		}
	}
}

int main(){

printf("%p\n", base);

int *ptr1 = (int *)new_malloc(sizeof(int));
//new_free(ptr1);

printf("ptr being made\n");
int *ptr2 = (int *)new_malloc(sizeof(int));

new_free(ptr1);

*ptr2 = 2;

//printf("%d\n", sizeof(Block));
//printf("%p\n", base);

//printf("%p -> %d\n", ptr1, *ptr1);
//printf("%p -> %d\n", ptr2, *ptr2);

//new_free(ptr1);

printf("new pointer being made\n");
int *ptr3 = (int *)new_malloc(sizeof(int));

*ptr3 = 3;

printf("%p -> %d\n", ptr2, *ptr2);
printf("%p -> %d\n", ptr3, *ptr3);

new_free(ptr2);
new_free(ptr3);

int *ptr = (int *)new_malloc(131073);

//printf("%p", ptr);

new_free(ptr);

return 0;
}
