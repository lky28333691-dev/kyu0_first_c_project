#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100 // 주소록에 저장할 수 있는 최대 연락처 수를 100으로 정의
#define MAX_NAME_LEN 50 // 연락처에 저장할 이름의 최대 길이를 50자로 정의
#define MAX_PHONE_LEN 15 // 연락처에 저장할 전화번호의 최대 길이를 15자로 정의

typedef struct {
	char name[MAX_NAME_LEN];
	char phone[MAX_PHONE_LEN];
} Contact;

void load_contacts(Contact *contacts[], int *count, const char *filename_contact);
void add_contact(Contact *contacts[], int *count);
void view_contacts(const Contact *contacts[], int count);
void search_contact(const Contact *contacts[], int count);
void save_contacts(const Contact *contacts[], int count, const char *filename_contact);
void delete_contact(Contact *contacts[], int *count);
void show_menu();

int main(void) {
	Contact *contacts[MAX_CONTACTS];
	int contact_count;
	const char* filename_contact = "contacts.txt";

	load_contacts(contacts, &contact_count, filename_contact);
	
	int choice;

	while (1) {
		show_menu();
		scanf_s("%d", &choice);

		switch (choice) {
			case 1:
				add_contact(contacts, &contact_count);
				break;
			case 2:
				view_contacts(contacts, contact_count);
				break;
			case 3:
				search_contact(contacts, contact_count);
				break;
			case 4:
				delete_contact(contacts, &contact_count);
				break;
			case 5:
				save_contacts(contacts, contact_count, filename_contact);
				break;
			case 6:
				printf("주소록 프로그램을 종료합니다.\n");
				save_contacts(contacts, contact_count, filename_contact);
				return 0;
			default:
				printf("잘못된 선택입니다. 다시 시도해주세요.\n");
		}
	}

	return 0;
}

void load_contacts(Contact *contacts[], int* count, const char* filename_contact) {
	FILE* file = fopen(filename_contact, "r");
	if (file == NULL) {
		printf("연락처 파일이 없습니다. 새로운 파일을 생성합니다.\n");
		*count = 0;
		return;
	}

	*count = 0;
	while (*count < MAX_CONTACTS) {
		// 새 연락처를 위한 메모리 동적 할당
		contacts[*count] = (Contact*)malloc(sizeof(Contact));
		if (contacts[*count] == NULL) {
			printf("메모리 할당 실패!\n");
			break;
		}

		// 파일에서 데이터를 읽고, EOF가 아니면 카운트 증가
		if (fscanf_s(file, "%s %s", contacts[*count]->name,MAX_NAME_LEN, contacts[*count]->phone, MAX_PHONE_LEN) != EOF) {
			(*count)++;
		}
		else {
			// EOF에 도달하면 할당했던 메모리 해제 후 루프 종료
			free(contacts[*count]);
			break;
		}
	}
	fclose(file);
	printf("연락처를 불러왔습니다. 총 %d개의 연락처가 있습니다.", *count);
}

void add_contact(Contact *contacts[], int* count) {
	if (*count >= MAX_CONTACTS) {
		printf("주소록이 가득 찼습니다.\n");
		return;
	}

	contacts[*count] = (Contact*)malloc(sizeof(Contact));
	if (contacts[*count] == NULL) {
		printf("메모리 할당 실패!\n");
		return;
	}
		
	printf("이름을 입력하세요: ");
	scanf_s("%s", contacts[*count]->name, MAX_NAME_LEN);
	printf("전화번호를 입력하세요: ");
	scanf_s("%s", contacts[*count]->phone, MAX_PHONE_LEN);

	(*count)++;
	printf("연락처가 추가되었습니다.\n");
}

void view_contacts(const Contact *contacts[], int count) {
	if (count == 0) {
		printf("저장된 연락처가 없습니다.\n");
		return;
	}

	printf("\n--- 연락처 목록 ---\n");
	for (int i = 0; i < count; i++) {
		printf("%d. 이름: %s, 전화번호: %s\n", i+1, contacts[i]->name, contacts[i]->phone);
	}
	printf("-------------------\n");
}

void search_contact(const Contact *contacts[], int count) {
	char search_name[MAX_NAME_LEN];
	printf("검색할 이름을 입력하세요: ");
	scanf_s("%s", search_name, MAX_NAME_LEN);

	int found = 0;
	for (int i = 0; i < count; i++) {
		if (strcmp(contacts[i]->name, search_name) == 0) {
			printf("연락처를 찾았습니다");
			printf("이름: %s, 전화번호: %s\n", contacts[i]->name, contacts[i]->phone);
			found = 1;
			break;
		}

		if (!found) {
			printf("'%s'라는 이름의 연락처를 찾을 수 없습니다.\n", search_name);
		}
	}
}

void save_contacts(const Contact *contacts[], int count, const char* filename_contact) {
	FILE* file = fopen(filename_contact, "w");
	if (file == NULL) {
		printf("파일 저장에 실패했습니다.\n");
		return;
	}

	for (int i = 0; i < count; i++) {
		fprintf(file, "%s %s\n", contacts[i]->name, contacts[i]->phone);
	}

	fclose(file);
	printf("연락처가 파일에 저장되었습니다.\n");
}

void delete_contact(Contact* contacts[], int* count) {
	char delete_name[MAX_NAME_LEN];
	printf("삭제할 연락처의 이름을 입력해주세요: ");
	scanf_s("%s", delete_name, MAX_NAME_LEN);

	int delete_index = -1;

	for (int i = 0; i < *count; i++) {
		if (strcmp(contacts[i]->name, delete_name) == 0) {
			delete_index = i;
			break;
		}
	}

	if (delete_index == -1) {
		printf("'%s'라는 이름의 연락처를 찾을 수 없습니다.\n",delete_name);
		return;
	}

	free(contacts[delete_index]);
	printf("연락처 (%s)가 삭제되었습니다.\n", delete_name);

	// 데이터 뒤쪽 항목을을 앞으로 당기기
	for (int i = delete_index; i < (*count) - 1; i++) {
		contacts[i] = contacts[i + 1];
	}

	// 배열의 마지막 빈 공간은 NULL로 설정, 카운트 감소
	contacts[*count - 1] = NULL;
	(*count)--;
}

void show_menu() {
	printf("\n--- 주소록 메뉴 ---\n");
	printf("1. 연락처 추가\n");
	printf("2. 연락처 목록 보기\n");
	printf("3. 연락처 검색\n");
	printf("4. 연락처 삭제\n");
	printf("5. 주소록 저장\n");
	printf("6. 종료\n");
	printf("---------------------\n");
	printf("원하는 메뉴를 선택하세요: ");
}