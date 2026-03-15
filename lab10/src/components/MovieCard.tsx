import type { Movie } from "../types/types";

export default function MovieCard({ movie }: { movie: Movie }) {
  return (
    <article>
      <h2>{movie.title}</h2>
    </article>
  );
}
