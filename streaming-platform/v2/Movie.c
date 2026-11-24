
#include "Movie.h"

/**
 * @brief Creates a new user.
 * Creates a new user with userID as its identification.
 *
 * @param userID The new user's identification
 *
 * @return 1 on success
 *         0 on failure
 */

int register_user(int userID)
{
	printf("R %d\n", userID);
	user_t *new_user = malloc(sizeof(user_t));
	if (!new_user)
		return 0;
	new_user->userID = userID;
	new_user->history = NULL;
	int hashvalue = hashfunction(userID);
	printf("Chain %d of users:\n", hashvalue);
	if (user_hashtable_p[hashvalue] != NULL)
	{
		new_user->next = user_hashtable_p[hashvalue];
	}
	else
	{
		new_user->next = NULL;
	}
	user_hashtable_p[hashvalue] = new_user;
	user_t *curr = user_hashtable_p[hashvalue];
	while (curr != NULL)
	{
		printf("%d\n", curr->userID);
		curr = curr->next;
	}
	printf("DONE\n");
	return 1;
}

/**
 * @brief Deletes a user.
 * Deletes a user with userID from the system, along with users' history tree.
 *
 * @param userID The new user's identification
 *
 * @return 1 on success
 *         0 on failure
 */

int unregister_user(int userID)
{
	printf("U %d\n", userID);
	int skipkey = 1;
	int hashvalue = hashfunction(userID);
	printf("Chain %d of users:\n", hashvalue);
	user_t *curr = user_hashtable_p[hashvalue];
	if (curr == NULL)
		return 0;
	if (curr->userID == userID)
	{
		curr->history = NULL;
		if (curr->next != NULL)
		{
			user_hashtable_p[hashvalue] = user_hashtable_p[hashvalue]->next;
		}
		else
		{
			user_hashtable_p[hashvalue] = NULL;
		}
		free(curr);
		skipkey = 0;
	}
	if (skipkey)
	{
		user_t *prev;
		while (curr->userID != userID && curr != NULL)
		{
			prev = curr;
			curr = curr->next;
		}
		if (curr == NULL)
			return 0;
		curr->history = NULL;
		prev->next = curr->next;
		free(curr);
	}
	user_t *current = user_hashtable_p[hashvalue];
	while (current != NULL)
	{
		printf("%d\n", current->userID);
		current = current->next;
	}
	printf("DONE\n");
	return 1;
}

/**
 * @brief Add new movie to new release binary tree.
 * Create a node movie and insert it in 'new release' binary tree.
 *
 * @param movieID The new movie identifier
 * @param category The category of the movie
 * @param year The year movie released
 *
 * @return 1 on success
 *         0 on failure
 */

int add_new_movie(int movieID, int category, int year)
{
	if (category == 0)
	{
		printf("A %d HORROR %d \n", movieID, year);
	}
	else if (category == 1)
	{
		printf("A %d SCIFI %d \n", movieID, year);
	}
	else if (category == 2)
	{
		printf("A %d DRAMA %d \n", movieID, year);
	}
	else if (category == 3)
	{
		printf("A %d ROMANCE %d \n", movieID, year);
	}
	else if (category == 4)
	{
		printf("A %d DOCUMENTARY %d \n", movieID, year);
	}
	else if (category == 5)
	{
		printf("A %d COMEDY %d \n", movieID, year);
	}
	int alreadyin = 0;
	if (root_new_movie == NULL)
	{
		root_new_movie = malloc(sizeof(new_movie_t));
		root_new_movie->movieID = movieID;
		root_new_movie->category = category;
		root_new_movie->year = year;
		root_new_movie->watchedCounter = 0;
		root_new_movie->sumScore = 0;
		root_new_movie->lc = NULL;
		root_new_movie->rc = NULL;
	}
	else
	{
		new_movie_t *curr = root_new_movie;
		new_movie_t *node;
		new_movie_t *parent;
		while (1)
		{
			if (movieID < curr->movieID)
			{
				parent = curr;
				curr = curr->lc;
			}
			else if (movieID > curr->movieID)
			{
				parent = curr;
				curr = curr->rc;
			}
			else if (movieID == curr->movieID)
			{
				alreadyin = 1;
				break;
			}
			if (curr == NULL)
			{
				node = malloc(sizeof(new_movie_t));
				node->movieID = movieID;
				node->category = category;
				node->year = year;
				node->watchedCounter = 0;
				node->sumScore = 0;
				node->lc = NULL;
				node->rc = NULL;
				if (parent->movieID > node->movieID)
				{
					parent->lc = node;
				}
				else
				{
					parent->rc = node;
				}
				break;
			}
		}
	}
	printf("New releases Tree:\n   new_releases:");
	inorder_transversal(root_new_movie, 0);
	printf("\nDONE\n");
	return alreadyin ? 0 : 1;
}

/**
 * @brief Distribute the movies from new release binary tree to the array of categories.
 *
 * @return 1 on success
 *         0 on failure
 */

int distribute_movies(void)
{
	printf("D\nMovie Category Array:\n");
	n = 0, current_category = 0;
	inorder_transversal(root_new_movie, 1);
	inorder_transversal(root_new_movie, 2);
	create_new_tree(&root_movie0, 0, n - 1, tempArray0);
	printf("    HORROR:");
	inorder_transversalD(root_movie0);
	printf("\n");
	n = 0, current_category = 1;
	inorder_transversal(root_new_movie, 1);
	inorder_transversal(root_new_movie, 2);
	create_new_tree(&root_movie1, 0, n - 1, tempArray1);
	printf("    SCIFI:");
	inorder_transversalD(root_movie1);
	printf("\n");
	n = 0, current_category = 2;
	inorder_transversal(root_new_movie, 1);
	inorder_transversal(root_new_movie, 2);
	create_new_tree(&root_movie2, 0, n - 1, tempArray2);
	printf("    DRAMA:");
	inorder_transversalD(root_movie2);
	printf("\n");
	n = 0, current_category = 3;
	inorder_transversal(root_new_movie, 1);
	inorder_transversal(root_new_movie, 2);
	create_new_tree(&root_movie3, 0, n - 1, tempArray3);
	printf("    ROMANCE:");
	inorder_transversalD(root_movie3);
	printf("\n");
	n = 0, current_category = 4;
	inorder_transversal(root_new_movie, 1);
	inorder_transversal(root_new_movie, 2);
	create_new_tree(&root_movie4, 0, n - 1, tempArray4);
	printf("    DOCUMENTARY:");
	inorder_transversalD(root_movie4);
	printf("\n");
	n = 0, current_category = 5;
	inorder_transversal(root_new_movie, 1);
	inorder_transversal(root_new_movie, 2);
	create_new_tree(&root_movie5, 0, n - 1, tempArray5);
	printf("    DRAMA:");
	inorder_transversalD(root_movie5);
	inorder_transversal(root_new_movie, 3);
	printf("\nDONE\n");
	category_array[0] = root_movie0;
	if (category_array[0] == NULL)
	{
		category_array[0] = sentinel;
	}
	else
	{
		connectSentinel(category_array[0]);
	}
	category_array[1] = root_movie1;
	if (category_array[1] == NULL)
	{
		category_array[1] = sentinel;
	}
	else
	{
		connectSentinel(category_array[1]);
	}
	category_array[2] = root_movie2;
	if (category_array[2] == NULL)
	{
		category_array[2] = sentinel;
	}
	else
	{
		connectSentinel(category_array[2]);
	}
	category_array[3] = root_movie3;
	if (category_array[3] == NULL)
	{
		category_array[3] = sentinel;
	}
	else
	{
		connectSentinel(category_array[3]);
	}
	category_array[4] = root_movie4;
	if (category_array[4] == NULL)
	{
		category_array[4] = sentinel;
	}
	else
	{
		connectSentinel(category_array[4]);
	}
	category_array[5] = root_movie5;
	if (category_array[5] == NULL)
	{
		category_array[5] = sentinel;
	}
	else
	{
		connectSentinel(category_array[5]);
	}
	return 1;
}

/**
 * @brief User rates the movie with identification movieID with score
 *
 * @param userID The identifier of the user
 * @param category The Category of the movie
 * @param movieID The identifier of the movie
 * @param score The score that user rates the movie with id movieID
 *
 * @return 1 on success
 *         0 on failure
 */

int watch_movie(int userID, int category, int movieID, int score)
{
	if (category == 0)
	{
		printf("W %d HORROR %d %d\n", userID, movieID, score);
	}
	else if (category == 1)
	{
		printf("W %d SCIFI %d %d\n", userID, movieID, score);
	}
	else if (category == 2)
	{
		printf("W %d DRAMA %d %d\n", userID, movieID, score);
	}
	else if (category == 3)
	{
		printf("W %d ROMANCE %d %d\n", userID, movieID, score);
	}
	else if (category == 4)
	{
		printf("W %d DOCUMENTARY %d %d\n", userID, movieID, score);
	}
	else if (category == 5)
	{
		printf("W %d COMEDY %d %d\n", userID, movieID, score);
	}
	movie_t *curr = category_array[category];
	movie_t *him = inorder_transversalW_search(curr, movieID);
	if (him == sentinel)
		return 0;
	him->watchedCounter = him->watchedCounter + 1;
	him->sumScore = him->sumScore + score;
	userMovie_t *newNode = malloc(sizeof(userMovie_t));
	newNode->movieID = movieID;
	newNode->category = category;
	newNode->score = score;
	printf("History Tree of user %d:", userID);
	int hashvalue = hashfunction(userID);
	user_t *currentu = user_hashtable_p[hashvalue];
	while (currentu->userID != userID && currentu != NULL)
		currentu = currentu->next;
	if (currentu == NULL)
		return 0;
	currentu->history = LeafOrientedBinarySearchTreeInsert(currentu->history, newNode);
	inorder_transversalUW(currentu->history);
	printf("\nDONE\n");
	return 1;
}

/**
 * @brief Identify the best rating score movie and cluster all the movies of a category.
 *
 * @param userID The identifier of the user
 * @param score The minimum score of a movie
 *
 * @return 1 on success
 *         0 on failure
 */

int filter_movies(int userID, int score)
{
	printf("F %d %d\n    ", userID, score);
	aboveScore = score;
	num_filtered_movies = 0;
	int i;
	for (i = 0; i < 6; i++)
		inorder_transversalM(category_array[i], 2);
	movie_t **hip_array = malloc(num_filtered_movies * sizeof(movie_t *));
	int position = 0;
	for (i = 0; i < 6; i++)
		inorder_transversalF(category_array[i], hip_array, &position);
	heapsort(hip_array, num_filtered_movies);
	for (i = 0; i < num_filtered_movies; i++)
	{
		double x = hip_array[i]->sumScore / hip_array[i]->watchedCounter;
		printf("%d %lf   ", hip_array[i]->movieID, x);
	}
	printf("\nDONE\n");
	return 1;
}

/**
 * @brief Find movies from categories withn median_score >= score t
 *
 * @param userID The identifier of the user
 * @param category Array with the categories to search.
 * @param score The minimum score the movies we want to have
 *
 * @return 1 on success
 *         0 on failure
 */

int user_stats(int userID)
{
	int ScoreSum = 0, counter = 0;
	double MScore = 0;
	int hashvalue = hashfunction(userID);
	user_t *currentu = user_hashtable_p[hashvalue];
	while (currentu != NULL)
	{
		if (currentu->userID == userID)
			break;
		currentu = currentu->next;
	}
	if (currentu == NULL)
		return 0;
	FindNextLeaf(currentu->history, &ScoreSum, &counter);
	if (counter)
		MScore = ScoreSum / counter;
	printf("Q %d %lf\nDONE\n", userID, MScore);
	return 1;
}

/**
 * @brief Search for a movie with identification movieID in a specific category.
 *
 * @param movieID The identifier of the movie
 * @param category The category of the movie
 *
 * @return 1 on success
 *         0 on failure
 */

int search_movie(int movieID, int category)
{
	printf("I");
	IDtosearch = movieID;
	CategoryGiven = category;
	if (category == 0)
	{
		inorder_transversalM(category_array[0], 1);
	}
	else if (category == 1)
	{
		inorder_transversalM(category_array[1], 1);
	}
	else if (category == 2)
	{
		inorder_transversalM(category_array[2], 1);
	}
	else if (category == 3)
	{
		inorder_transversalM(category_array[3], 1);
	}
	else if (category == 4)
	{
		inorder_transversalM(category_array[4], 1);
	}
	else if (category == 5)
	{
		inorder_transversalM(category_array[5], 1);
	}
	printf("\nDONE\n");
	return 1;
}

/**
 * @brief Prints the movies in movies categories array.
 * @return 1 on success
 *         0 on failure
 */

int print_movies(void)
{
	printf("M\nMovie Category Array:\n");
	printf("    HORROR:");
	inorder_transversalM(category_array[0], 0);
	printf("\n");
	printf("    SCIFI:");
	inorder_transversalM(category_array[1], 0);
	printf("\n");
	printf("    DRAMA:");
	inorder_transversalM(category_array[2], 0);
	printf("\n");
	printf("    ROMANCE:");
	inorder_transversalM(category_array[3], 0);
	printf("\n");
	printf("    DOCUMENTARY:");
	inorder_transversalM(category_array[4], 0);
	printf("\n");
	printf("    DRAMA:");
	inorder_transversalM(category_array[5], 0);
	printf("\nDONE\n");
	return 1;
}

/**
 * @brief Prints the users hashtable.
 * @return 1 on success
 *         0 on failure
 */

int print_users(void)
{
	printf("P");
	user_t *currentu;
	int i;
	for (i = 0; i < max_users; i++)
	{
		if (user_hashtable_p[i] != NULL)
		{
			printf("\nChain %d of Users:", i);
			currentu = user_hashtable_p[i];
			while (currentu != NULL)
			{
				printf("\n    %d\n    History Tree:", currentu->userID);
				inorder_transversalP(currentu->history);
				printf("\n");
				currentu = currentu->next;
			}
		}
	}
	printf("\nDONE\n");
	return 1;
}

/*more functions*/

int init_structures()
{
	user_hashtable_p = malloc(sizeof(user_t *) * max_users);
	if (!user_hashtable_p)
		return 0;
	for (int i = 0; i < max_users; i++)
		user_hashtable_p[i] = NULL;
	new_movie_t *root_new_movie;
	root_movie0 = NULL;
	root_movie1 = NULL;
	root_movie2 = NULL;
	root_movie3 = NULL;
	root_movie4 = NULL;
	root_movie5 = NULL;
	c0 = 0;
	c1 = 0;
	c2 = 0;
	c3 = 0;
	c4 = 0;
	c5 = 0;
	sentinel = malloc(sizeof(movie_t *));
	sentinel->movieID = -1;
	return 1;
}

int hashfunction(int userID)
{
	int p_gI = userID % (sizeof(primes_g) / sizeof(primes_g[0]));
	return (userID * primes_g[p_gI]) % max_users;
}

void inorder_transversal(new_movie_t *node, int mode)
{ /*multipurpose inorder transversal*/
	if (node == NULL)
		return;
	inorder_transversal(node->lc, mode);
	if (mode == 0)
	{
		printf("%d ", node->movieID);
	}
	else if (mode == 1)
	{
		if (node->category == current_category)
			n++;
	}
	else if (mode == 2)
	{
		if (node->category == 0)
		{
			movie_t *n = malloc(sizeof(movie_t));
			n->movieID = node->movieID;
			n->sumScore = node->sumScore;
			n->watchedCounter = node->watchedCounter;
			n->year = node->year;
			tempArray0[c0] = n;
			c0++;
		}
		else if (node->category == 1)
		{
			movie_t *n = malloc(sizeof(movie_t));
			n->movieID = node->movieID;
			n->sumScore = node->sumScore;
			n->watchedCounter = node->watchedCounter;
			n->year = node->year;
			tempArray1[c1] = n;
			c1++;
		}
		else if (node->category == 2)
		{
			movie_t *n = malloc(sizeof(movie_t));
			n->movieID = node->movieID;
			n->sumScore = node->sumScore;
			n->watchedCounter = node->watchedCounter;
			n->year = node->year;
			tempArray2[c2] = n;
			c2++;
		}
		else if (node->category == 3)
		{
			movie_t *n = malloc(sizeof(movie_t));
			n->movieID = node->movieID;
			n->sumScore = node->sumScore;
			n->watchedCounter = node->watchedCounter;
			n->year = node->year;
			tempArray3[c3] = n;
			c3++;
		}
		else if (node->category == 4)
		{
			movie_t *n = malloc(sizeof(movie_t));
			n->movieID = node->movieID;
			n->sumScore = node->sumScore;
			n->watchedCounter = node->watchedCounter;
			n->year = node->year;
			tempArray4[c4] = n;
			c4++;
		}
		else
		{
			movie_t *n = malloc(sizeof(movie_t));
			n->movieID = node->movieID;
			n->sumScore = node->sumScore;
			n->watchedCounter = node->watchedCounter;
			n->year = node->year;
			tempArray5[c5] = n;
			c5++;
		}
	}
	else if (mode == 3)
	{
		free(node);
	}
	inorder_transversal(node->rc, mode);
}

void inorder_transversalD(movie_t *node)
{
	if (node == NULL)
		return;
	inorder_transversalD(node->lc);
	printf("%d ", node->movieID);
	inorder_transversalD(node->rc);
}

void create_new_tree(movie_t **root_movie, int low, int high, movie_t **tempArray)
{
	int mid = 0;
	if (high < low)
		return;
	mid = low + ((high - low) / 2);
	BinarySearchTreeInsert(root_movie, tempArray[mid]);
	create_new_tree(root_movie, low, mid - 1, tempArray);
	create_new_tree(root_movie, mid + 1, high, tempArray);
}

movie_t *BinarySearchTreeInsert(movie_t **r, movie_t *q)
{
	movie_t *newNode = NULL;
	movie_t *ptr = NULL;
	movie_t *prevPtr = NULL;
	ptr = *r;
	while (ptr != NULL)
	{
		if (ptr->movieID == q->movieID)
			return ptr;

		prevPtr = ptr;
		if (q->movieID < ptr->movieID)
		{
			ptr = ptr->lc;
		}
		else
		{
			ptr = ptr->rc;
		}
	}
	newNode = malloc(sizeof(movie_t));
	if (newNode == NULL)
		return NULL;
	newNode->movieID = q->movieID;
	newNode->sumScore = q->sumScore;
	newNode->watchedCounter = q->watchedCounter;
	newNode->year = q->year;
	newNode->lc = NULL;
	newNode->rc = NULL;
	if (*r == NULL)
	{
		*r = newNode;
	}
	else
	{
		if (q->movieID < prevPtr->movieID)
		{
			prevPtr->lc = newNode;
		}
		else
		{
			prevPtr->rc = newNode;
		}
	}
	return newNode;
}

movie_t *inorder_transversalW_search(movie_t *node, int key)
{
	if (node->movieID == -1)
		return NULL;
	movie_t *found = inorder_transversalW_search(node->lc, key);
	if (found != NULL)
		return found;
	if (node->movieID == key)
		return node;
	return inorder_transversalW_search(node->rc, key);
}

userMovie_t *LeafOrientedBinarySearchTreeInsert(userMovie_t *root, userMovie_t *newNode)
{
	if (root == NULL)
		return newNode;
	userMovie_t *current = root;
	userMovie_t *parent = NULL;
	while (current != NULL)
	{
		parent = current;
		if (newNode->movieID < current->movieID)
		{
			current = current->lc;
		}
		else if (newNode->movieID > current->movieID)
		{
			current = current->rc;
		}
		else
		{
			userMovie_t *leaf = malloc(sizeof(userMovie_t));
			leaf->parent = parent;
			if (newNode->movieID < parent->movieID)
			{
				parent->lc = leaf;
				leaf->lc = newNode;
				leaf->rc = current;
			}
			else
			{
				parent->rc = leaf;
				leaf->rc = newNode;
				leaf->lc = current;
			}
			return root;
		}
	}
	userMovie_t *leaf = malloc(sizeof(userMovie_t));
	leaf->parent = parent;
	if (newNode->movieID < parent->movieID)
	{
		parent->lc = leaf;
	}
	else
	{
		parent->rc = leaf;
	}
	leaf->lc = newNode;
	leaf->rc = NULL;
	return root;
}

void inorder_transversalUW(userMovie_t *node)
{
	if (node == NULL)
		return;
	inorder_transversalUW(node->lc);
	if ((node->lc == NULL && node->rc == NULL) || node->parent == NULL)
		printf("\n    %d ", node->movieID);
	inorder_transversalUW(node->rc);
}

void inorder_transversalF(movie_t *node, movie_t **hip_array, int *position)
{
	if (node->movieID == -1)
		return;
	inorder_transversalF(node->lc, hip_array, position);
	double average_score;
	if (node->watchedCounter != 0)
	{
		average_score = node->sumScore / node->watchedCounter;
	}
	else
	{
		average_score = 0;
	}
	if (average_score >= aboveScore)
	{
		hip_array[*position] = node;
		(*position)++;
	}
	inorder_transversalF(node->rc, hip_array, position);
}

void heapsort(movie_t **arr, int n)
{
	max_heapF(arr, n);
	int i;
	for (i = n - 1; i > 0; i--)
	{
		movie_t *temp = arr[0];
		arr[0] = arr[i];
		arr[i] = temp;
		heapifyF(arr, i, 0);
	}
}

void max_heapF(movie_t **arr, int n)
{
	int i;
	for (i = n / 2 - 1; i >= 0; i--)
		heapifyF(arr, n, i);
}

void heapifyF(movie_t **arr, int n, int i)
{
	int biggest = i;
	int left = 2 * i + 1;
	int right = 2 * i + 2;
	if (left < n && arr[left] != NULL && arr[biggest] != NULL && (arr[left]->sumScore / arr[left]->watchedCounter) > (arr[biggest]->sumScore / arr[biggest]->watchedCounter))
		biggest = left;
	if (right < n && arr[right] != NULL && arr[biggest] != NULL && (arr[right]->sumScore / arr[right]->watchedCounter) > (arr[biggest]->sumScore / arr[biggest]->watchedCounter))
		biggest = right;
	if (biggest != i)
	{
		movie_t *temp = arr[i];
		arr[i] = arr[biggest];
		arr[biggest] = temp;
		heapifyF(arr, n, biggest);
	}
}

void FindNextLeaf(userMovie_t *node, int *ScoreSum, int *counter)
{
	if (node == NULL)
		return;
	FindNextLeaf(node->lc, ScoreSum, counter);
	if ((node->lc == NULL && node->rc == NULL) || node->parent == NULL)
	{
		*ScoreSum += node->score;
		*counter += 1;
	}
	FindNextLeaf(node->rc, ScoreSum, counter);
}

void inorder_transversalP(userMovie_t *node)
{
	if (node == NULL)
		return;
	inorder_transversalP(node->lc);
	if ((node->lc == NULL && node->rc == NULL) || node->parent == NULL)
		printf("\n        %d %d", node->movieID, node->score);
	inorder_transversalP(node->rc);
}

void inorder_transversalM(movie_t *node, int mode)
{
	if (node->movieID == -1)
		return;
	inorder_transversalM(node->lc, mode);
	if (mode == 0)
	{
		printf("%d ", node->movieID);
	}
	else if (mode == 1)
	{
		if (node->movieID == IDtosearch)
		{
			if (CategoryGiven == 0)
			{
				printf(" %d HORROR %d", node->movieID, node->year);
			}
			else if (CategoryGiven == 1)
			{
				printf(" %d SCIFI %d", node->movieID, node->year);
			}
			else if (CategoryGiven == 2)
			{
				printf(" %d DRAMA %d", node->movieID, node->year);
			}
			else if (CategoryGiven == 3)
			{
				printf(" %d ROMANCE %d", node->movieID, node->year);
			}
			else if (CategoryGiven == 4)
			{
				printf(" %d DOCUMENTARY %d", node->movieID, node->year);
			}
			else if (CategoryGiven == 5)
			{
				printf(" %d COMEDY %d", node->movieID, node->year);
			}
		}
	}
	else if (mode == 2)
	{
		double average_score;
		if (node->watchedCounter != 0)
		{
			average_score = node->sumScore / node->watchedCounter;
		}
		else
		{
			average_score = 0;
		}
		if (average_score >= aboveScore)
			num_filtered_movies++;
	}
	inorder_transversalM(node->rc, mode);
}

void connectSentinel(movie_t *root)
{
	if (root == NULL || root == sentinel)
		return;
	connectSentinel(root->lc);
	if (root->lc == NULL)
		root->lc = sentinel;
	if (root->rc == NULL)
		root->rc = sentinel;
	connectSentinel(root->rc);
}