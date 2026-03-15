import { Link } from "react-router-dom";
import "./NavBar.css";

export default function NavBar() {
  return (
    <nav>
      <Link to="/">Home</Link>
      <Link to="/actors">Actors</Link>
      <Link to="/directors">Directors</Link>
    </nav>
  );
}
