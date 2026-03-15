export interface Movie {
  id: number;
  title: string;
  time: number;
  genres: string[];
}

export interface Person {
  id: string;
  name: string;
  movies: string[];
}
